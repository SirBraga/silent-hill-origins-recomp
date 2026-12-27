// Native replacement (HLE) of whole lots of the VU1 programs of the game: L, P1, P2, P3, P4 and S (skinned). Each
// microprogram is translated as one function (black_vu1_hle_draw.inc) that runs every lot, the ones it draws and the
// ones it throws away, and hands its packets to the same XGKICK engine as the recompiled code.
//
// VU memory, registers, flags, cycles and packets are left exactly as the program leaves them. A lot that
// is refused is refused before anything is written, and the recompiled program runs as usual.
//
// The lots of L and P1..P4, the first run of the meshes of L, and the lots of two programs of the
// characters (C1 and C2), of three of the rooms with fog (F1..F3) and of four that draw on the screen (N), which have no
// translation, go further: ps2_vu1_native.h is plain C++ that reads the mesh and writes the packet. Same packets and cycles, but
// of the state only what somebody reads later is kept.
//
// Some exits of L and F2 run code that the sum of the program does not cover: it has a sum of its own (kResto), and only a lot
// that asks for one of those exits needs it to match.
//
// PS2X_VU_NATIVE=0       use the translated microprogram for those lots too
// PS2X_VU_HLE=0          leave every lot to the recompiled program (the native path is on by default)
// PS2X_VU_HLE_VERIFY=1   run the native path on a shadow engine that delivers nothing, always run the recompiled
//                        program, and compare state, memory, cycles and every packet (cycle of its XGKICK and bytes);
//                        for the lots of ps2_vu1_native.h, of state and memory only what they promise to keep, and that
//                        they write nowhere else than the original does
// PS2X_VU_HLE_VERIFY=2   the native path runs for real, and what it does not keep is filled with garbage; beside it the
//                        recompiled code runs every program, with state and VU memory of its own. A program that reads
//                        something that was not kept sends out another packet
// PS2X_VU_HLE_STATS=1    print the lots of each program: taken, refused by reason, cycles
//
// x86 with SSE4.1 only: there is no NEON version, and other targets compile this file to a stub.
#include "runtime/ps2_vu1.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <memory>
#include <utility>
#include <vector>

#if defined(PS2X_VU_SIMD) && defined(__SSE4_1__)
#include <smmintrin.h>

// The kernels assume the mode of runFast(): round toward zero, FTZ and DAZ.
namespace
{
inline __m128 hLd(const float *D, uint32_t a) { return _mm_loadu_ps(D + 4u * (a & 1023u)); }
template <int M> inline void hSt(float *D, uint32_t a, __m128 v)
{
    float *p = D + 4u * (a & 1023u);
    if constexpr (M == 15) _mm_storeu_ps(p, v);
    else
    {
        alignas(16) float t[4];
        _mm_store_ps(t, v);
        if constexpr (M == 7) std::memcpy(p, t, 12);
        else if constexpr (M == 14) std::memcpy(p + 1, t + 1, 12);
        else
            for (int c = 0; c < 4; ++c)
                if (M >> c & 1) std::memcpy(p + c, t + c, 4);
    }
}
inline uint32_t hIl(const float *D, uint32_t a, int c) { uint16_t v; std::memcpy(&v, D + 4u * (a & 1023u) + c, 2); return v; }
inline void hIs(float *D, uint32_t a, int c, uint32_t v) { v &= 0xFFFFu; std::memcpy(D + 4u * (a & 1023u) + c, &v, 4); }
// Exponent 255 reads as the largest finite value; denormals are left to DAZ.
inline __m128 hFin(__m128 v)
{
    const __m128i b = _mm_min_epi32(_mm_castps_si128(v), _mm_set1_epi32(0x7F7FFFFF));
    return _mm_castsi128_ps(_mm_min_epu32(b, _mm_set1_epi32(int(0xFF7FFFFFu))));
}
inline __m128 hNorm(__m128 v) { return _mm_mul_ps(hFin(v), _mm_set1_ps(1.0f)); }
inline float hS(__m128 v, int c) { alignas(16) float t[4]; _mm_store_ps(t, v); return t[c]; }
inline __m128 hQ(float r, uint32_t di, uint32_t &st) { st = (st & 0xFCFu) | di | (di << 6); return _mm_set1_ps(r); }
inline __m128 hDiv(float n, float d, uint32_t &st)
{
    constexpr float grande = 0x1.fffffep127f;
    if (d == 0.0f) return hQ(std::signbit(n) != std::signbit(d) ? -grande : grande, n == 0.0f ? 0x10u : 0x20u, st);
    return hQ(n / d, 0u, st);
}
inline __m128 hRsqrt(float n, float v, uint32_t &st)
{
    constexpr float grande = 0x1.fffffep127f;
    const float d = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(std::fabs(v))));
    if (d == 0.0f) return hQ(std::signbit(n) ? -grande : grande, n == 0.0f ? 0x10u : 0x20u, st);
    return hQ(n / d, v < 0.0f ? 0x10u : 0u, st);
}
// +x -x +y -y +z -z
inline uint32_t hClip(__m128 v, __m128 l)
{
    const __m128 a = _mm_andnot_ps(_mm_set1_ps(-0.0f), _mm_shuffle_ps(l, l, 0xFF)), m = _mm_xor_ps(a, _mm_set1_ps(-0.0f));
    const uint32_t p = uint32_t(_mm_movemask_ps(_mm_cmpgt_ps(v, a))), n = uint32_t(_mm_movemask_ps(_mm_cmplt_ps(v, m)));
    return (p & 1u) | (n & 1u) << 1 | (p & 2u) << 1 | (n & 2u) << 2 | (p & 4u) << 2 | (n & 4u) << 3;
}
// VU1Interpreter::fzLaneFlags() plus the MAC layout. kind: 0 x+y, 1 x-y, 2 x*y; dest as in the instruction (x = 8).
inline uint32_t hMac(__m128 vx, __m128 vy, int kind, int dest, uint32_t *status = nullptr)
{
    alignas(16) float x[4], y[4];
    _mm_store_ps(x, vx); _mm_store_ps(y, vy);
    uint32_t mac = 0, all = 0;
    for (int c = 0; c < 4; ++c)
    {
        const uint32_t lane = 8u >> c;
        if (!(uint32_t(dest) & lane)) continue;
        const auto op = [](float v) { uint32_t b; std::memcpy(&b, &v, 4); if (!(b & 0x7F800000u)) b &= 0x80000000u; std::memcpy(&v, &b, 4); return double(v); };
        const double l = op(x[c]), r = op(y[c]);
        uint32_t f;
        if (kind == 2 && (l == 0.0 || r == 0.0)) f = 1u | (std::signbit(l) != std::signbit(r) ? 2u : 0u);
        else
        {
            const double e = kind == 0 ? l + r : kind == 1 ? l - r : l * r, m = std::fabs(e);
            f = std::signbit(e) ? 2u : 0u;
            if (m < 0x1p-126) f |= m >= 0x1p-149 ? 5u : 1u;
        }
        mac |= (f & 1u ? lane : 0u) | (f & 2u ? lane << 4 : 0u) | (f & 4u ? lane << 8 : 0u);
        all |= f;
    }
    if (status) *status = all;
    return mac;
}
inline void hFimFlags(VU1State &s, uint32_t st, __m128 x, __m128 y, int kind, int dest)
{
    uint32_t f = 0;
    s.mac = hMac(x, y, kind, dest, &f);
    s.status = (st & 0xFF0u) | f | (f << 6);
}

// The clip test of the programs, for four vertices at a time: matrix in columns, limits from VU memory.
struct Recorte
{
    __m128 xx, xy, xw, yx, yy, yw, zx, zy, zw, tx, ty, tw, kx, ky, kz, oz;
    Recorte(const float *D, __m128 mx, __m128 my, __m128 mz, __m128 mt)
    {
#define HLE_B(v, c) _mm_shuffle_ps(v, v, _MM_SHUFFLE(c, c, c, c))
        mx = hFin(mx); my = hFin(my); mz = hFin(mz); mt = _mm_add_ps(hFin(mt), _mm_setzero_ps());
        const __m128 c21 = hFin(hLd(D, 1021)), c22 = hFin(hLd(D, 1022));
        kx = HLE_B(c21, 1); oz = HLE_B(c21, 2); ky = HLE_B(c22, 1); kz = HLE_B(c22, 2);
        xx = HLE_B(mx, 0); xy = HLE_B(mx, 1); xw = HLE_B(mx, 3); yx = HLE_B(my, 0); yy = HLE_B(my, 1); yw = HLE_B(my, 3);
        zx = HLE_B(mz, 0); zy = HLE_B(mz, 1); zw = HLE_B(mz, 3); tx = HLE_B(mt, 0); ty = HLE_B(mt, 1); tw = HLE_B(mt, 3);
#undef HLE_B
    }
    // f[plane]: the vertices of i..i+3 outside +x -x +y -y +z -z; past the last one, the last one again.
    template <class Pos> void fora(uint32_t i, uint32_t N, Pos &pos, __m128 (&f)[6]) const
    {
        __m128 a = pos(i), b = pos(std::min(i + 1, N - 1)), c = pos(std::min(i + 2, N - 1)), d = pos(std::min(i + 3, N - 1));
        _MM_TRANSPOSE4_PS(a, b, c, d);
#define HLE_T(p, q, r, t) _mm_add_ps(_mm_add_ps(_mm_add_ps(t, _mm_mul_ps(p, a)), _mm_mul_ps(q, b)), _mm_mul_ps(r, c))
        const __m128 X = HLE_T(xx, yx, zx, tx), Y = HLE_T(xy, yy, zy, ty), W = HLE_T(xw, yw, zw, tw), sinal = _mm_set1_ps(-0.0f);
#undef HLE_T
        const __m128 w = _mm_andnot_ps(sinal, W), n = _mm_or_ps(sinal, W);
        const __m128 px = _mm_mul_ps(X, kx), py = _mm_mul_ps(Y, ky), pz = _mm_add_ps(oz, _mm_mul_ps(kz, W));
        f[0] = _mm_cmpgt_ps(px, w); f[1] = _mm_cmplt_ps(px, n); f[2] = _mm_cmpgt_ps(py, w); f[3] = _mm_cmplt_ps(py, n); f[4] = _mm_cmpgt_ps(pz, w); f[5] = _mm_cmplt_ps(pz, n);
    }
};
// How many triangles of the strip 0..N-1 (3 <= N <= 128) cross the clip volume: neither inside it nor outside one same plane.
template <class Pos> inline uint32_t hCortados(const float *D, uint32_t N, __m128 mx, __m128 my, __m128 mz, __m128 mt, Pos pos)
{
    const Recorte r(D, mx, my, mz, mt);
    struct Mascara { uint64_t b[2]; }; // bit i: vertex i
    Mascara m[6]{};
    __m128 f[6];
    for (uint32_t i = 0; i < N; i += 4)
    {
        r.fora(i, N, pos, f);
        for (int k = 0; k < 6; ++k) m[k].b[i >> 6] |= uint64_t(_mm_movemask_ps(f[k])) << (i & 63u);
    }
    uint32_t cortados = 0;
    for (uint32_t w = 0; 64u * w < N - 2u; ++w)
    {
        uint64_t algum = 0, todos = 0;
        for (const Mascara &v : m)
        {
            const uint64_t resto = w == 0u ? v.b[1] : 0u, a = v.b[w], b = a >> 1 | resto << 63, c = a >> 2 | resto << 62;
            algum |= a | b | c;
            todos |= a & b & c;
        }
        const uint32_t t = std::min(N - 2u - 64u * w, 64u); // bit t: vertices t, t+1 and t+2
        cortados += uint32_t(std::popcount(algum & ~todos & (~0ull >> (64u - t))));
    }
    return cortados;
}
inline uint32_t hW(const float *D, uint32_t q, int c) { uint32_t v; std::memcpy(&v, D + 4u * q + c, 4); return v; }

// ---- The programs ----
// Generated by ps2recomp/diagnostics/vu1_hle_draw_gen.py from the microcode. Without the file nothing is taken.
#if __has_include("black_vu1_hle_draw.inc")
inline __m128 hFtoi(__m128 v, float k)
{
    const __m128 e = _mm_mul_ps(v, _mm_set1_ps(k));
    return _mm_castsi128_ps(_mm_xor_si128(_mm_cvttps_epi32(e), _mm_castps_si128(_mm_cmpge_ps(e, _mm_set1_ps(2147483648.0f)))));
}
// The sign bits of the MAC: the masks of these programs read nothing else.
inline uint32_t hSinal(__m128 v, int dest)
{
    const uint32_t m = uint32_t(_mm_movemask_ps(v));
    return ((m & 1u) << 7 | (m & 2u) << 5 | (m & 4u) << 3 | (m & 8u) << 1) & (uint32_t(dest) << 4);
}
// The same with the zero bits. A result below the smallest normal is already zero here (FTZ).
inline uint32_t hSinalZero(__m128 v, int dest)
{
    const uint32_t m = uint32_t(_mm_movemask_ps(_mm_cmpeq_ps(v, _mm_setzero_ps())));
    return hSinal(v, dest) | (((m & 1u) << 3 | (m & 2u) << 1 | (m & 4u) >> 1 | (m & 8u) >> 3) & uint32_t(dest));
}
inline __m128 hErcpr(float v) { return _mm_set1_ps(v != 0.0f ? 1.0f / v : v); }
// The engine copies a packet when it is asked for the time, so a store into the packet in flight must ask first.
// hTamanho: qwords of the packet at `a` (one PACKED tag; anything else counts as the whole memory).
using Kick = uint64_t (*)(VU1Interpreter &, uint64_t, uint32_t);
constexpr uint32_t kSoTransfere = ~0u; // address for hleKick(): only bring the transfer up to the cycle; 0 when it is over
inline uint32_t hTamanho(const float *D, uint32_t a)
{
    const uint32_t x = hW(D, a & 1023u, 0), y = hW(D, a & 1023u, 1), nreg = y >> 28;
    return (x & 0x8000u) != 0u && (y >> 26 & 3u) == 0u ? std::min(1u + (x & 0x7FFFu) * (nreg != 0u ? nreg : 16u), 1024u) : 1024u;
}
inline void hGuarda(VU1Interpreter &ctx, Kick kick, uint32_t ax, uint32_t &an, uint64_t cycle, uint32_t a)
{
    if (((a - ax) & 1023u) < an) [[unlikely]]
        an = kick(ctx, cycle, kSoTransfere) != 0u ? an : 0u;
}
#include "black_vu1_hle_draw.inc"
#include "black_vu1_hle_veil.inc"
#define PS2X_VU1_HLE_DRAW 1
#endif

// ---- Dispatch ----
enum Familia { FamL, FamP1, FamP2, FamP3, FamP4, FamS, FamC1, FamC2, FamF1, FamF2, FamF3, FamA1, FamA2, FamM, FamC3, FamC4, FamN, FamV, FamNenhuma }; // the ones of kPrograma first, in its order
constexpr const char *kFamilia[FamNenhuma] = {"L", "P1", "P2", "P3", "P4", "S", "C1", "C2", "F1", "F2", "F3", "A1", "A2", "M", "C3", "C4", "N", "V"};
// Why a lot was left to the recompiled program.
enum Motivo { Tomado, Estado, Entrada, Vertices, Opcoes, Orcamento, MotivoFim };
constexpr const char *kMotivo[MotivoFim] = {"taken", "state", "entry", "vertices", "options", "budget"};

#if defined(PS2X_VU1_HLE_DRAW)
using KernelLote = uint64_t (*)(VU1State &, uint8_t *, uint32_t, uint32_t, uint64_t, VU1Interpreter &, Kick);
struct Programa
{
    KernelLote lote; // null: only in ps2_vu1_native.h
    const uint16_t (*faixas)[2]; // the code its lots can reach, and the sum of it
    size_t quantas;
    uint64_t soma;
    uint32_t entrada[3]; // after a lot that drew, after a discarded one, after the first run of the mesh
};
// The lots of the characters: skinning and lights, then the projection, then the exit.
constexpr uint16_t kFaixasC1[][2] = {{0x1b0, 0x260}, {0x268, 0x3d8}, {0x588, 0xda0}, {0x1098, 0x10a8}, {0x1488, 0x1740}, {0x3a40, 0x3a70}, {0x3bb8, 0x3d28}};
constexpr uint16_t kFaixasC2[][2] = {{0x198, 0x248}, {0x250, 0x3c0}, {0x570, 0xd88}, {0x1048, 0x1058}, {0x1420, 0x16d8}, {0x3c10, 0x3c40}};
constexpr uint16_t kFaixasC3[][2] = {{0x0, 0x68}, {0x100, 0x128}, {0x138, 0x1f8}, {0x200, 0x2d8}, {0x3b8, 0xbd0}, {0xdd0, 0xdd8}, {0xf20, 0x10a8}, {0x2880, 0x28b0}, {0x29f8, 0x2b68}};
constexpr uint16_t kFaixasC4[][2] = {{0x0, 0x68}, {0x100, 0x128}, {0x138, 0x1f0}, {0x1f8, 0x368}, {0x518, 0xd30}, {0x1028, 0x1038}, {0x1180, 0x1308}, {0x2ae0, 0x2b10}, {0x2c58, 0x2dc8}};
constexpr uint64_t kSomaC3 = 0xaac5bc35c710e541ull, kSomaC4 = 0x2f79661dc4336988ull;
// The meshes with fog, from the first run on: the setup, the colours, and the exits of ps2_vu1_native.h.
constexpr uint16_t kFaixasF1[][2] = {{0x0, 0x128}, {0x138, 0x1c8}, {0xbd8, 0xc70}, {0xd28, 0xdd8}, {0xf30, 0x10b8}, {0x1438, 0x1e18}, {0x27e8, 0x2aa0}};
constexpr uint16_t kFaixasF2[][2] = {{0x0, 0x60}, {0x68, 0x88}, {0x90, 0xf0}, {0xf8, 0x120}, {0x130, 0x1c0}, {0xbd0, 0xc68}, {0xd20, 0xd28}, {0xe50, 0xfc8}, {0x1300, 0x1ed0}, {0x2a80, 0x2ab0}};
constexpr uint16_t kFaixasF3[][2] = {{0x0, 0x60}, {0x68, 0x88}, {0x90, 0xf0}, {0xf8, 0x120}, {0x130, 0x1c0}, {0xbd0, 0xc68}, {0xd20, 0xdd0}, {0xef8, 0x1070}, {0x13a8, 0x1f78}, {0x2b28, 0x2b58}};
// The characters without perspective, from the first run on.
constexpr uint16_t kFaixasA1[][2] = {{0x0, 0x60}, {0xe8, 0x110}, {0x120, 0x1d8}, {0x1e0, 0x350}, {0x500, 0xd18}, {0xfd8, 0x1228}, {0x3110, 0x3140}};
constexpr uint16_t kFaixasA2[][2] = {{0x0, 0x60}, {0xf0, 0x1c0}, {0x1c8, 0x338}, {0x4e8, 0xd00}, {0xfc0, 0x1110}, {0x2cb8, 0x2ce8}};
// The rigid meshes that are not cut, from the first run on.
constexpr uint16_t kFaixasM[][2] = {{0x0, 0x88}, {0xc0, 0xf0}, {0x130, 0x1c0}, {0xbd0, 0xc68}, {0xd20, 0xd28}, {0xfd0, 0x1110}, {0x1cf0, 0x1d20}};
// The triangles that are already on the screen.
constexpr uint16_t kFaixasN[][2] = {{0x0, 0x170}};
constexpr uint64_t kSomaN = 0x4814fcdf76c8edd5ull;
constexpr uint64_t kSomaM = 0x1a76754469900559ull;
constexpr uint64_t kSomaA1 = 0x83f34d58b8c49112ull, kSomaA2 = 0x451835b72495fe17ull;
constexpr uint64_t kSomaF1 = 0x02e95f3aa55341c1ull, kSomaF2 = 0x8f19947bb226a6e2ull, kSomaF3 = 0x35a87f3d8061931eull;
constexpr uint64_t kSomaC1 = 0xbf28fba746b9db2full, kSomaC2 = 0x9a1a941a09e686acull;
constexpr Programa kPrograma[] = {{hleLotL, kFaixasL, std::size(kFaixasL), kSomaL, {0x3968u, 0x3968u, 0x3968u}},
                                  {hleLotP1, kFaixasP1, std::size(kFaixasP1), kSomaP1, {0x10f0u, 0x2208u, 0x0dc0u}},
                                  {hleLotP2, kFaixasP2, std::size(kFaixasP2), kSomaP2, {0x11e8u, 0x2308u, 0x0e88u}},
                                  {hleLotP3, kFaixasP3, std::size(kFaixasP3), kSomaP3, {0x1c20u, 0x2d40u, 0x18c0u}},
                                  {hleLotP4, kFaixasP4, std::size(kFaixasP4), kSomaP4, {0x1080u, 0x22c0u, 0x0c70u}},
                                  {hleLotS, kFaixasS, std::size(kFaixasS), kSomaS, {0x2d78u, 0x2d78u, 0x2d78u}},
                                  {nullptr, kFaixasC1, std::size(kFaixasC1), kSomaC1, {0x3a68u, 0x3a68u, 0x3a68u}},
                                  {nullptr, kFaixasC2, std::size(kFaixasC2), kSomaC2, {0x3c38u, 0x3c38u, 0x3c38u}},
                                  {nullptr, kFaixasF1, std::size(kFaixasF1), kSomaF1, {0x2810u, 0x2810u, 0x0u}},
                                  {nullptr, kFaixasF2, std::size(kFaixasF2), kSomaF2, {0x2aa8u, 0x2aa8u, 0x0u}},
                                  {nullptr, kFaixasF3, std::size(kFaixasF3), kSomaF3, {0x2b50u, 0x2b50u, 0x0u}},
                                  {nullptr, kFaixasA1, std::size(kFaixasA1), kSomaA1, {0x3138u, 0x3138u, 0x0u}},
                                  {nullptr, kFaixasA2, std::size(kFaixasA2), kSomaA2, {0x2ce0u, 0x2ce0u, 0x0u}},
                                  {nullptr, kFaixasM, std::size(kFaixasM), kSomaM, {0x1d18u, 0x1d18u, 0x0u}},
                                  {nullptr, kFaixasC3, std::size(kFaixasC3), kSomaC3, {0x28a8u, 0x28a8u, 0x0u}},
                                  {nullptr, kFaixasC4, std::size(kFaixasC4), kSomaC4, {0x2b08u, 0x2b08u, 0x0u}},
                                  {nullptr, kFaixasN, std::size(kFaixasN), kSomaN, {0x168u, 0x168u, 0x0u}},
                                  // Black meshes with fog, clipped (the dark side of the sanatorium): the only way through it that the game takes.
                                  {hleLotV, kFaixasV, std::size(kFaixasV), kSomaV, {0x0f20u, 0x2040u, 0x0be8u}}};
// The second material of L (0x22a in q1023.y) and of P1..P4 (8 in 1023.x), only in ps2_vu1_native.h: the code that
// kPrograma does not sum.
struct Extra { uint16_t faixas[3][2]; uint64_t soma; };
// The unlit skinning of C2, and its exits (MalhaT).
constexpr Extra kSemLuzC2 = {{{0xd90, 0xf10}, {0x1060, 0x1260}, {0x22c8, 0x2fb0}}, 0x1360cf9dba634d89ull};
// The lights and the loose triangles of L and of F2, and the exit of F2 without fog.
constexpr Extra kResto[2] = {{{{0x228, 0xc28}, {0x2cf0, 0x3938}, {0x8, 0x0}}, 0x1babff5ffef6700aull},
                             {{{0x1c8, 0xbc8}, {0xd30, 0xe48}, {0x1ed8, 0x2a78}}, 0xd9e16a0518edcf06ull}};
// The exit of C1 with the test against the screen volume (MalhaR).
constexpr Extra kCorteC1 = {{{0x23e8, 0x2f48}, {0x3a78, 0x3bb0}, {0x8, 0x0}}, 0x344a3978cd4fc96dull};
constexpr Extra kMaterial2[5] = {{{{0x1150, 0x1408}, {0x3940, 0x3950}, {0x8, 0x0}}, 0xe2bd7bf625d4d262ull},
                                 {{{0xac8, 0xad0}, {0x8, 0x0}, {0x8, 0x0}}, 0x3a2982ae2a010ab5ull},
                                 {{{0xb78, 0xb80}, {0x8, 0x0}, {0x8, 0x0}}, 0xcfdd81d5cefdda0eull},
                                 {{{0xc70, 0xcf0}, {0x13e8, 0x15b8}, {0x8, 0x0}}, 0xe682164c3c8d85e3ull},
                                 {{{0x930, 0x938}, {0x8, 0x0}, {0x8, 0x0}}, 0xa289844de81d9cb6ull}};
// The game loads other programs after these ones in the same image, so the image hash does not tell them: what counts
// is the code that the lots reach. pair(pc) returns the two words of a pair.
constexpr uint64_t kSomaVazia = 14695981039346656037ull;
template <class Par> uint64_t somaDoCodigo(Par par, uint32_t de, uint32_t ate, uint64_t soma = kSomaVazia)
{
    for (uint32_t pc = de; pc <= ate; pc += 8u)
    {
        const auto [baixa, alta] = par(pc);
        soma = (soma ^ baixa) * 1099511628211ull;
        soma = (soma ^ alta) * 1099511628211ull;
    }
    return soma;
}
template <class Par> bool temExtra(Par par, const Extra &e)
{
    uint64_t soma = kSomaVazia;
    for (const uint16_t (&x)[2] : e.faixas)
        soma = somaDoCodigo(par, x[0], x[1], soma);
    return soma == e.soma;
}
template <class Par> Familia familiaDoCodigo(Par par)
{
    for (int f = 0; f < int(std::size(kPrograma)); ++f)
    {
        const Programa &p = kPrograma[f];
        uint64_t soma = kSomaVazia;
        for (size_t i = 0; i < p.quantas; ++i)
            soma = somaDoCodigo(par, p.faixas[i][0], p.faixas[i][1], soma);
        if (soma == p.soma)
            return static_cast<Familia>(FamL + f);
    }
    return FamNenhuma;
}
// The native path does not stop halfway, so the longest lot must fit in the cycles left. What costs is clipping, up to
// some 1200 cycles for a triangle: with every triangle cut a lot could pass the 65536 cycles that the game gives to a
// run. So the whole of them is asked for, and lots with more than kCortados triangles to clip are refused; the ones in plain
// C++ add up what each triangle can take (cruzam()).
constexpr uint64_t kCota = 65536u;
constexpr uint32_t kCortados = 32u;

// The skinned program. Its clip test needs the skinned vertices, so the triangles to clip are not counted: with at most
// kVerticesS vertices the longest lot fits in kCota even when all of them are cut.
constexpr uint32_t kVerticesS = 43u;
Motivo aceitaS(const VU1State &s, const float *D, uint64_t sobra)
{
    const uint32_t N = s.itop, a = uint32_t(s.vi[13]) & 0xFFFFu, b = uint32_t(s.vi[14]) & 0xFFFFu; // the two output buffers
    if (N < 3u || N > kVerticesS || s.top + 5u * N > 430u)
        return Vertices;
    if (!((a == 430u && b == 565u) || (a == 565u && b == 430u)) || s.vi[15] != 0x138 / 8 || hW(D, 1018, 1) >> 26 != 0xCu)
        return Opcoes;
    static constexpr uint16_t saidas[] = {0x1000 / 8, 0x1120 / 8, 0x12a0 / 8, 0x13e8 / 8, 0x15d0 / 8};
    if (std::find(std::begin(saidas), std::end(saidas), hW(D, 1023, 1) & 0xFFFFu) == std::end(saidas))
        return Opcoes;
    // The light list has to end: another type, or no type at all, ends it.
    uint32_t q = 980u;
    for (uint32_t tamanho = 1u; tamanho != 0u; q += tamanho)
    {
        if (q > 1008u)
            return Opcoes;
        const uint32_t tipo = hW(D, q, 3) & 0xFFFFu;
        tamanho = tipo == 2u ? 1u : tipo == 1u || tipo == 128u ? 2u : tipo == 129u || tipo == 130u ? 3u : 0u;
    }
    return sobra < kCota ? Orcamento : Tomado;
}

// Everything here is read before the lot writes anything. The values are the only ones the proof covers: other
// material options stay with the recompiled program.
Motivo aceita(Familia f, const VU1State &s, const uint8_t *mem, uint64_t sobra)
{
    const float *const D = reinterpret_cast<const float *>(mem);
    const Programa &p = kPrograma[f];
    const uint32_t pc = s.pc, N = s.itop;
    if (p.lote == nullptr) // PS2X_VU_NATIVE=0
        return Opcoes;
    if (pc != p.entrada[0] && pc != p.entrada[1] && pc != p.entrada[2])
        return Entrada;
    const auto vi = [&s](int r) { return uint32_t(s.vi[r]) & 0xFFFFu; };
    const auto meia = [D](uint32_t q, int c) { return hW(D, q, c) & 0xFFFFu; };
    const uint32_t molde = hW(D, 1018, 1) >> 26; // GIFtag: PACKED, and how many registers
    if (f == FamS)
        return aceitaS(s, D, sobra);
    bool opcoes = f == FamV || meia(1023, 2) == 0u; // V does not read it
    if (f == FamL || f == FamP3) // no lights, and vertices that are not blended
        opcoes = opcoes && meia(980, 3) == 0u && (hW(D, 1020, 3) & 0x7FFFFFFFu) == 0u;
    if (f == FamL)
    {
        if (N < 3u || N > 68u || s.top + 4u * N > 552u)
            return Vertices;
        const uint32_t a = vi(13), b = vi(14); // the two output buffers
        opcoes = opcoes && ((a == 552u && b == 764u) || (a == 764u && b == 552u)) && vi(15) == 0x198u / 8u && meia(1023, 1) == 0x1ff8u / 8u;
    }
    else
    {
        if (N < 4u || N > 64u || s.top + 4u * N > 512u)
            return Vertices;
        const auto saida = [](uint32_t v) { return v == 512u || v == 725u; }; // the two output buffers
        opcoes = opcoes && vi(4) == 0x8000u && saida(vi(2)) && saida(vi(pc == p.entrada[2] ? 1 : 3)) && meia(1023, 0) == 10u;
    }
    if (!opcoes || molde != 0xCu)
        return Opcoes;
    const auto matriz = [&s, f](int c) { static constexpr uint8_t vf[2][4] = {{28, 29, 30, 31}, {2, 3, 1, 4}}; return _mm_loadu_ps(s.vf[vf[f != FamL][c]]); }; // x, y, z, translation
    if (sobra < kCota || hCortados(D, N, matriz(0), matriz(1), matriz(2), matriz(3), [D, top = s.top](uint32_t i) { return hFin(hLd(D, top + 4 * i)); }) > kCortados)
        return Orcamento;
    return Tomado;
}
#endif

int verificacao() { const char *v = std::getenv("PS2X_VU_HLE_VERIFY"); return v && (v[0] == '1' || v[0] == '2') ? v[0] - '0' : 0; }
#if defined(PS2X_VU1_HLE_DRAW)
#include "ps2_vu1_native.h"
// What the lots of ps2_vu1_native.h keep: see MalhaL::fica().
bool familiaP(Familia f) { return f >= FamP1 && f <= FamP4; }
bool familiaF(Familia f) { return f >= FamF1 && f <= FamF3; }
const MalhaC::Variante &varianteC(Familia f) { return MalhaC::kVariante[f >= FamC3 ? f - FamC3 + 2 : f - FamC1]; }
bool familiaA(Familia f) { return f == FamA1 || f == FamA2; }
bool ficaVf(Familia f, int r, int c) { return r == 14 && c == 2 ? MalhaL::catorze : r == 15 && c == 3 && (familiaP(f) || f == FamN) ? MalhaF::quinze : f == FamN ? MalhaN::ficaVf(r, c) : f == FamL ? MalhaL::ficaVf(r, c) : familiaP(f) ? MalhaP::ficaVf(f - FamP1, r, c) : f == FamS ? MalhaS::ficaVf(r, c) : familiaF(f) ? MalhaF::ficaVf(r, c) : MalhaC::ficaVf(r, c); }
bool ficaI(Familia f) { return f == FamP1; }
bool ficaVi(Familia f, int r) { return f == FamN ? MalhaN::ficaVi(r) : f == FamL ? MalhaL::ficaVi(r) : familiaP(f) ? MalhaP::ficaVi(r) : f == FamS ? MalhaS::ficaVi(r) : familiaF(f) ? MalhaF::ficaVi(r) : MalhaC::ficaVi(r); }
bool fica(Familia f, const VU1State &s, Lote l, uint32_t q, uint32_t c, bool &doLote)
{
    // The lights scale the normals of a mesh without bones in groups of four, those after the mesh too: an x that was not kept
    // (MalhaL::solta()) is still not.
    if (const uint32_t o = q - s.top; (f == FamL || f == FamF2 || f == FamC3 || f == FamC4) && q >= s.top + 4u * s.itop && o < 4u * ((s.itop + 3u) & ~3u) && (o & 3u) == 3u && MalhaL::solta(q, c))
    {
        doLote = true;
        return false;
    }
    if (f == FamC2 && MalhaT::sua(uint32_t(s.vi[12]) & 0xFFFFu))
        return MalhaS::fica(s, s.top, s.itop, l, q, c, doLote);
    if (f == FamC1 && MalhaR::sua(s))
        return MalhaR::fica(s, s.top, s.itop, l, q, c, doLote);
    if (familiaP(f))
        return MalhaP::fica(s, s.top, s.itop, l, q, c, doLote);
    if (familiaF(f))
        return MalhaF::fica(MalhaF::kVariante[f - FamF1], s, s.top, s.itop, l, q, c, doLote);
    if (familiaA(f))
        return MalhaA::fica(s, s.top, s.itop, q, c, doLote);
    if (f == FamN)
        return MalhaN::fica(s.top, s.itop, q, c, doLote);
    if (f == FamM)
        return MalhaM::fica(s, s.top, s.itop, q, c, doLote);
    if (f == FamS)
        return MalhaS::fica(s, s.top, s.itop, l, q, c, doLote);
    return f == FamL ? MalhaL::fica(s, s.top, s.itop, l, q, c, doLote) : MalhaC::fica(varianteC(f), s, s.top, s.itop, q, c, doLote);
}
#endif
bool ligado(const char *nome) { const char *v = std::getenv(nome); return v && v[0] == '1'; }
// PS2X_VU_HLE_VERIFY
// Who did the last lot taken: the translated program, or ps2_vu1_native.h (three ways).
enum Caminho { Traduzido, Descartado, Desenhado, Recortado };
struct Estatistica
{
    uint64_t nativos[FamNenhuma][4]{}; // by Caminho
    uint64_t lotes[FamNenhuma][MotivoFim]{}, ciclos[FamNenhuma]{}, maior[FamNenhuma]{}, verificados = 0, diferentes = 0, pacotes = 0, chamadas = 0, sujos = 0, pulados = 0, ignorados = 0;
    bool paralelo = false;
    // The programs of no family: the sum of their first pairs, where they started and the options in q1023.x.
    struct Fora { uint64_t programa; uint32_t pc, opcoes; uint64_t vezes, ciclos; };
    std::vector<Fora> fora;
    size_t emFora = SIZE_MAX; // the one that is running
    uint64_t comecoFora = 0;
    void anotaFora(uint64_t programa, uint32_t pc, uint32_t opcoes, uint64_t agora)
    {
        size_t i = 0;
        while (i < fora.size() && (fora[i].programa != programa || fora[i].pc != pc || fora[i].opcoes != opcoes))
            ++i;
        if (i == fora.size())
        {
            if (i == 64u)
                return;
            fora.push_back({programa, pc, opcoes, 0, 0});
        }
        ++fora[i].vezes;
        emFora = i;
        comecoFora = agora;
    }
    void terminaFora(uint64_t agora)
    {
        if (emFora < fora.size() && agora > comecoFora)
            fora[emFora].ciclos += agora - comecoFora;
        emFora = SIZE_MAX;
    }
    ~Estatistica()
    {
        if (chamadas != 0 && (ligado("PS2X_VU_HLE_STATS") || verificacao() != 0))
            imprime(verificacao() != 0);
    }
    void imprime(bool verifica) const
    {
        const auto u = [](uint64_t v) { return static_cast<unsigned long long>(v); };
        for (int f = 0; f < FamNenhuma; ++f)
        {
            uint64_t total = 0;
            for (uint64_t n : lotes[f])
                total += n;
            if (total == 0)
                continue;
            std::fprintf(stderr, "[vu-hle] %s taken %llu/%llu (%llu cycles, longest %llu)", kFamilia[f], u(lotes[f][Tomado]), u(total), u(ciclos[f]), u(maior[f]));
            for (int m = Tomado + 1; m < MotivoFim; ++m)
                if (lotes[f][m] != 0)
                    std::fprintf(stderr, " %s=%llu", kMotivo[m], u(lotes[f][m]));
            std::fprintf(stderr, "\n");
        }
        for (int f = 0; f < FamNenhuma; ++f)
            if (const uint64_t (&n)[4] = nativos[f]; n[Descartado] + n[Desenhado] + n[Recortado] != 0)
                std::fprintf(stderr, "[vu-hle] %s native: %llu drawn, %llu discarded, %llu cut\n", kFamilia[f], u(n[Desenhado]), u(n[Descartado]), u(n[Recortado]));
        for (const Fora &x : fora)
            std::fprintf(stderr, "[vu-hle] no family %016llx pc 0x%x options %u: %llu runs, %llu cycles\n", u(x.programa), x.pc, x.opcoes, u(x.vezes), u(x.ciclos));
        if (verifica)
            std::fprintf(stderr, "[vu-hle] verified=%llu packets=%llu mismatches=%llu%s\n", u(verificados), u(pacotes), u(diferentes), paralelo ? " (side by side)" : "");
        if (ignorados != 0)
            std::fprintf(stderr, "[vu-hle] %llu packets differ only in the fourth word of ST, which the GS ignores\n", u(ignorados));
        if (paralelo)
            std::fprintf(stderr, "[vu-hle] side by side: %llu runs with garbage before them, %llu not compared\n", u(sujos), u(pulados));
    }
};
} // namespace

// PS2X_VU_HLE_VERIFY: the native path runs on `sombra`, a second engine with its own copy of the VU memory, whose
// packets only go to `nativo`; the packets of the recompiled run are observed on their way to the GS.
struct VU1Interpreter::HleCheck
{
    struct Pacote { uint64_t ciclo; std::vector<uint8_t> bytes; };
    struct Lista { const VU1Interpreter *motor = nullptr; std::vector<Pacote> pacotes; };
    std::unique_ptr<VU1Interpreter> sombra;
    std::vector<uint8_t> data, dataAntes;
    VU1State antes; // with dataAntes: before the lot
    Lista nativo, real;
    XgkickSink tapAnterior = nullptr;
    void *contextoAnterior = nullptr;
    int family = 0;
    Caminho caminho = Traduzido;
    bool pending = false;
    struct Paralela; // PS2X_VU_HLE_VERIFY=2
    static bool comecaParalela(VU1Interpreter &v, const uint8_t *data, uint64_t budgetEnd);

    static void anota(void *lista, const uint8_t *dados, uint32_t tamanho)
    {
        Lista &l = *static_cast<Lista *>(lista);
        l.pacotes.push_back({l.motor->m_xgkick.issueCycle, std::vector<uint8_t>(dados, dados + tamanho)});
    }
    static void observa(void *check, const uint8_t *dados, uint32_t tamanho)
    {
        HleCheck &c = *static_cast<HleCheck *>(check);
        anota(&c.real, dados, tamanho);
        if (c.tapAnterior)
            c.tapAnterior(c.contextoAnterior, dados, tamanho);
    }
};

VU1Interpreter::HleCheck &VU1Interpreter::hleCheck()
{
    static thread_local HleCheck check;
    return check;
}
static thread_local Estatistica g_hleStats;
static thread_local Caminho g_caminho = Traduzido;
static thread_local Familia g_familia = FamNenhuma; // of the last lot taken
static bool g_nativo = [] { const char *e = std::getenv("PS2X_VU_NATIVE"); return !(e && e[0] == '0'); }();
static int hleVerify() { static const int v = verificacao(); return v; }
static bool hleStats() { static const bool v = ligado("PS2X_VU_HLE_STATS"); return v; }

bool VU1Interpreter::hleEnabled()
{
    static const bool v = []{ const char *e = std::getenv("PS2X_VU_HLE"); return !(e && e[0] == '0'); }() || hleVerify() != 0;
    return v;
}

// Also lets the transfer catch up (kSoTransfere). XGKICK: the pair waits for the transfer in progress, one qword every two cycles, as in flushPipelines().
uint64_t VU1Interpreter::hleKick(VU1Interpreter &vu, uint64_t cycle, uint32_t address)
{
    vu.m_cycle = cycle;
#if defined(PS2X_VU1_HLE_DRAW)
    if (address == kSoTransfere)
    {
        if (vu.m_xgkick.active)
            vu.syncXgkickSlow();
        return vu.m_xgkick.active;
    }
#endif
    if (vu.m_xgkick.active)
        vu.flushPipelines();
    vu.startXgkick(address);
    return vu.m_cycle;
}

// Runs the lot on this engine, or refuses it with nothing written. Returns a Motivo.
int VU1Interpreter::hleRun(int family, uint8_t *vuData, uint64_t budgetEnd)
{
    const uint64_t sobra = budgetEnd - m_cycle;
    const Familia f = static_cast<Familia>(family);
#if defined(PS2X_VU1_HLE_DRAW)
    g_caminho = Traduzido;
    if ((f == FamL || familiaP(f) || f == FamS) && g_nativo && sobra >= kCota)
    {
        static thread_local MalhaL malhaL;
        static thread_local MalhaP malhaP;
        static thread_local MalhaS malhaS;
        static thread_local MalhaD malhaD;
        const uint64_t inicio = m_cycle;
        uint64_t total = 0;
        const auto entrega = [&](uint64_t ciclo, uint32_t q) { return hleKick(*this, inicio + ciclo, q) - inicio; };
        const Lote l = f == FamS ? malhaS.desenha(m_state, vuData, m_state.top, m_state.itop, total, entrega) :
                       f == FamL && MalhaL::comLuz(reinterpret_cast<const float *>(vuData)) ? malhaD.desenha(m_state, vuData, m_state.top, m_state.itop, kCota, total, entrega) :
                       f == FamL ? malhaL.desenha(m_state, vuData, m_state.top, m_state.itop, kCota, total, entrega) : malhaP.desenha(f - FamP1, m_state, vuData, m_state.top, m_state.itop, kCota, total, entrega);
        if (total != 0u)
        {
            m_cycle = inicio + total;
            g_caminho = l == Lote::Desenhado ? Desenhado : l == Lote::Descartado ? Descartado : Recortado;
            m_state.cycles = m_cycle;
            m_workingClip = m_state.clip;
            MalhaF::quinze |= f == FamS || (f == FamL && MalhaL::quinzeSua) || (familiaP(f) && malhaP.quinze); // the others leave the one that came
            return Tomado;
        }
        if (l == Lote::Cortado && f != FamS)
            return Orcamento;
    }
    if (kPrograma[f].lote == nullptr && g_nativo)
    {
        if (sobra < kCota)
            return Orcamento;
        static thread_local MalhaC malha;
        static thread_local MalhaT malhaT;
        static thread_local MalhaR malhaR;
        const auto kick = [this](uint64_t ciclo, uint32_t q) { return hleKick(*this, ciclo, q); };
        const bool semLuz = f == FamC2 && MalhaT::sua(m_state, reinterpret_cast<const float *>(vuData)), cortada = f == FamC1 && MalhaR::sua(m_state, reinterpret_cast<const float *>(vuData));
        static thread_local MalhaF malhaF;
        static thread_local MalhaA malhaA;
        Lote l = Lote::Desenhado;
        const Motivo m = f == FamM ? MalhaM::desenha(m_state, vuData, m_state.top, m_state.itop, m_cycle, kick) :
                         f == FamN ? MalhaN::desenha(m_state, vuData, m_state.top, m_state.itop, m_cycle, kick) :
                         familiaA(f) ? malhaA.desenha(MalhaA::kVariante[f - FamA1], m_state, vuData, m_state.top, m_state.itop, m_cycle, kick) :
                         familiaF(f) ? malhaF.desenha(f - FamF1, m_state, vuData, m_state.top, m_state.itop, kCota, m_cycle, l, kick) :
                         cortada ? malhaR.desenha(varianteC(f), m_state, vuData, m_state.top, m_state.itop, kCota, m_cycle, l, kick) :
                         semLuz ? malhaT.desenha(m_state, vuData, m_state.top, m_state.itop, m_cycle, l, kick) : malha.desenha(varianteC(f), m_state, vuData, m_state.top, m_state.itop, m_cycle, kick);
        if (m != Tomado)
            return m;
        g_caminho = l == Lote::Desenhado ? Desenhado : l == Lote::Descartado ? Descartado : Recortado;
        MalhaF::quinze |= familiaF(f) ? malhaF.testada || malhaF.simples || malhaF.acesa : f != FamN;
        m_state.cycles = m_cycle;
        m_workingClip = m_state.clip;
        return Tomado;
    }
    if (const Motivo m = aceita(f, m_state, vuData, sobra); m != Tomado)
        return m;
    MalhaL::catorze = false;
    m_cycle = kPrograma[f].lote(m_state, vuData, m_state.top, m_state.itop, m_cycle, *this, &hleKick);
    m_state.cycles = m_cycle;
    m_workingClip = m_state.clip;
    return Tomado;
#else
    return Entrada;
#endif
}

// Called by runFast(), in its floating-point mode, before the recompiled program. True: the lot is done.
bool VU1Interpreter::hleTry(uint32_t codeSize, uint8_t *vuData, uint32_t dataSize, uint64_t budgetEnd)
{
    if (codeSize != 16384u || dataSize != 16384u)
        return false;
    if (hleVerify() == 2 && !HleCheck::comecaParalela(*this, vuData, budgetEnd))
        return false;
    // The family of each image, worked out once.
    struct Vista { uint64_t hash = 0, comeco = 0; Familia f = FamNenhuma; bool valida = false, inicio = false, material2 = false, resto = false; };
    static thread_local Vista vistas[256];
    const uint64_t hash = m_analysis->hash;
    uint32_t onde = uint32_t(hash) & 255u; // a room has some twenty of them, in turns
    for (int k = 0; k < 7 && vistas[onde].valida && vistas[onde].hash != hash; ++k)
        onde = (onde + 1u) & 255u;
    Vista &v = vistas[onde];
    if (!v.valida || v.hash != hash)
    {
        v = {hash, 0, FamNenhuma, true, false, false, false};
#if defined(PS2X_VU1_HLE_DRAW)
        const auto par = [this](uint32_t pc) { return std::pair<uint32_t, uint32_t>(m_decodedCodeCache[pc >> 3].lower, m_decodedCodeCache[pc >> 3].upper); };
        v.f = familiaDoCodigo(par);
        v.comeco = somaDoCodigo(par, 0u, 0x138u);
        v.inicio = v.f <= FamC2 && somaDoCodigo(par, 0u, kInicio[v.f].fim) == kInicio[v.f].soma;
        v.material2 = (v.f == FamL || familiaP(v.f) || v.f == FamC2) && temExtra(par, v.f == FamC2 ? kSemLuzC2 : kMaterial2[v.f]);
        v.resto = (v.f == FamL || v.f == FamF2 || v.f == FamC1) && temExtra(par, v.f == FamC1 ? kCorteC1 : kResto[v.f == FamF2]);
#endif
    }
    const Familia f = v.f;
    Estatistica &st = g_hleStats;
    if (hleStats())
        st.terminaFora(m_cycle);
    if (f == FamNenhuma)
    {
        if (hleStats())
        {
            uint32_t opcoes;
            std::memcpy(&opcoes, vuData + 1023u * 16u, 4);
            st.anotaFora(v.comeco, m_state.pc, opcoes, m_cycle);
        }
        return false;
    }
    if ((++st.chamadas & 0xFFFFu) == 0u && hleStats())
        st.imprime(hleVerify() != 0);
    if (m_state.pc == 0u && f <= FamC2 && !v.inicio)
    {
        ++st.lotes[f][Entrada];
        return false;
    }
#if defined(PS2X_VU1_HLE_DRAW)
    const float *const D = reinterpret_cast<const float *>(vuData);
    if ((!v.material2 && (f == FamL ? MalhaL::naTela(m_state, D) : familiaP(f) ? MalhaP::material8(f - FamP1, m_state, D) : f == FamC2 && MalhaT::sua(m_state, D))) ||
        (!v.resto && (f == FamL ? MalhaL::emLista(m_state, D) || MalhaL::comLuz(D) : f == FamF2 ? MalhaF::pede(m_state, D) : f == FamC1 && MalhaR::sua(m_state, D))))
    {
        ++st.lotes[f][Entrada];
        return false;
    }
#endif
    if (budgetEnd <= m_cycle || m_state.ebit || m_state.branchPending || m_state.haltAfterDelaySlot || m_state.dBitEnabled || m_state.tBitEnabled || pipelinesPending())
    {
        ++st.lotes[f][Estado];
        return false;
    }
    const uint64_t before = m_cycle;
    VU1Interpreter *motor = this;
    HleCheck *const c = hleVerify() == 1 ? &hleCheck() : nullptr;
    uint8_t *data = vuData;
    if (c)
    {
        if (!c->sombra)
            c->sombra = std::make_unique<VU1Interpreter>(Unit::VU1);
        motor = c->sombra.get();
        motor->m_state = m_state;
        motor->m_cycle = m_cycle;
        motor->m_xgkick.active = false;
        c->data.assign(vuData, vuData + dataSize);
        data = c->data.data();
        c->dataAntes = c->data;
        c->antes = m_state;
        motor->m_activeVuData = data;
        motor->m_activeVuDataSize = dataSize;
        c->nativo.motor = motor;
        c->nativo.pacotes.clear();
        motor->setXgkickSink(&HleCheck::anota, &c->nativo); // a sink replaces the delivery to the GS
    }
    const int motivo = motor->hleRun(f, data, budgetEnd);
    ++st.lotes[f][motivo];
    if (motivo != Tomado)
        return false;
    ++st.nativos[f][g_caminho];
    g_familia = f;
    if (c)
        motor->flushPipelines(); // the end of the program waits for the last transfer; runFast() does it for the real one
    const uint64_t ciclos = motor->m_cycle - before;
    st.ciclos[f] += ciclos;
    st.maior[f] = std::max(st.maior[f], ciclos);
    if (!c)
        return true;
    c->pending = true;
    c->family = f;
    c->caminho = g_caminho;
    c->real.motor = this;
    c->real.pacotes.clear();
    c->tapAnterior = m_xgkickTap;
    c->contextoAnterior = m_xgkickTapContext;
    m_xgkickTap = &HleCheck::observa;
    m_xgkickTapContext = c;
    return false;
}

#if defined(PS2X_VU1_HLE_DRAW)
static Lote lote(Caminho c) { return c == Desenhado ? Lote::Desenhado : c == Descartado ? Lote::Descartado : Lote::Cortado; }
#endif
// The packet without the fourth word of each PACKED ST: the GS takes S, T and Q and drops the rest, and the programs
// leave there whatever a register or an older packet held.
static std::vector<uint8_t> semIgnoradas(std::vector<uint8_t> b)
{
    for (size_t at = 0; at + 16u <= b.size();)
    {
        uint32_t tag[4];
        std::memcpy(tag, b.data() + at, 16);
        at += 16u;
        const uint32_t nloop = tag[0] & 0x7FFFu, flg = tag[1] >> 26 & 3u, nreg = tag[1] >> 28 ? tag[1] >> 28 : 16u;
        if (flg == 0u)
            for (uint32_t i = 0; i < nloop * nreg && at + 16u <= b.size(); ++i, at += 16u)
            {
                const uint32_t r = i % nreg;
                if ((tag[2 + (r >> 3)] >> (4u * (r & 7u)) & 15u) == 2u)
                    std::memset(b.data() + at + 12u, 0, 4);
            }
        else
            at += 16u * size_t(flg == 1u ? (nloop * nreg + 1u) / 2u : nloop);
    }
    return b;
}
// What two runs of the same lot or program left: the first difference, in words.
struct Diferenca
{
    char campo[96] = "";
    void bytes(const char *nome, const void *x, const void *y, size_t n)
    {
        if (campo[0] != '\0' || std::memcmp(x, y, n) == 0)
            return;
        size_t i = 0;
        while (static_cast<const uint8_t *>(x)[i] == static_cast<const uint8_t *>(y)[i])
            ++i;
        std::snprintf(campo, sizeof campo, "%s, byte 0x%zx", nome, i);
    }
    void valor(const char *nome, uint64_t x, uint64_t y)
    {
        if (campo[0] == '\0' && x != y)
            std::snprintf(campo, sizeof campo, "%s, native %llu, recompiled %llu", nome, static_cast<unsigned long long>(x), static_cast<unsigned long long>(y));
    }
    void paradas(const VU1State &a, const VU1State &b)
    {
        valor("pc", a.pc, b.pc);
        valor("stop bits", a.ebit | a.branchPending << 1 | a.stoppedByD << 2 | a.stoppedByT << 3, b.ebit | b.branchPending << 1 | b.stoppedByD << 2 | b.stoppedByT << 3);
        valor("top/itop", uint64_t(a.top) << 32 | a.itop, uint64_t(b.top) << 32 | b.itop);
    }
    template <class Pacotes> void pacotes(const Pacotes &pn, const Pacotes &pr)
    {
        valor("number of packets", pn.size(), pr.size());
        for (size_t i = 0; campo[0] == '\0' && i < pn.size(); ++i)
        {
            char nome[40];
            std::snprintf(nome, sizeof nome, "packet %zu, cycle of the XGKICK", i);
            valor(nome, pn[i].ciclo, pr[i].ciclo);
            std::snprintf(nome, sizeof nome, "packet %zu, size", i);
            valor(nome, pn[i].bytes.size(), pr[i].bytes.size());
            std::snprintf(nome, sizeof nome, "packet %zu", i);
            if (campo[0] != '\0' || pn[i].bytes == pr[i].bytes)
                continue;
            const std::vector<uint8_t> x = semIgnoradas(pn[i].bytes), y = semIgnoradas(pr[i].bytes);
            g_hleStats.ignorados += x == y;
            bytes(nome, x.data(), y.data(), x.size());
        }
    }
#if defined(PS2X_VU1_HLE_DRAW)
    // What the lot does not keep but the original did not write either (it is as it was before the lot) has to be as it
    // was here too. `a0`, `ma0`, `b0`, `mb0`: before the lot; a: native, b: recompiled.
    // A write that ends with the value of the original is right: side by side, the original may write what was already
    // there (vf28.z = 0 in the first run of a mesh) where this side had garbage. Nor can
    // a word that the lot writes and does not keep be told from one that it should have left alone.
    void intactos(const VU1State &a0, const uint8_t *ma0, const VU1State &a, const uint8_t *ma, const VU1State &b0, const uint8_t *mb0, const VU1State &b, const uint8_t *mb, Familia f, Lote l)
    {
        const auto mudou = [](const void *x, const void *y) { return std::memcmp(x, y, 4) != 0; };
        char nome[60];
        for (int r = 0; r < 32; ++r)
            for (int c = 0; c < 4; ++c)
                if (!ficaVf(f, r, c) && !mudou(&b0.vf[r][c], &b.vf[r][c]) && mudou(&a0.vf[r][c], &a.vf[r][c]) && mudou(&a.vf[r][c], &b.vf[r][c]))
                {
                    std::snprintf(nome, sizeof nome, "vf%d.%c, which the original leaves alone", r, "xyzw"[c]);
                    bytes(nome, &a0.vf[r][c], &a.vf[r][c], 4);
                }
        for (int r = 0; r < 16; ++r)
            if (!ficaVi(f, r) && b0.vi[r] == b.vi[r] && a0.vi[r] != a.vi[r] && a.vi[r] != b.vi[r])
            {
                std::snprintf(nome, sizeof nome, "vi%d, which the original leaves alone", r);
                bytes(nome, &a0.vi[r], &a.vi[r], 4);
            }
        for (uint32_t i = 0; i < 4096u && campo[0] == '\0'; ++i)
        {
            bool doLote;
            if (mudou(mb0 + 4u * i, mb + 4u * i) || !mudou(ma0 + 4u * i, ma + 4u * i) || !mudou(ma + 4u * i, mb + 4u * i) || fica(f, b, l, i >> 2, i & 3u, doLote) || doLote)
                continue;
            std::snprintf(nome, sizeof nome, "memory the original leaves alone, qword %u.%c", i >> 2, "xyzw"[i & 3u]);
            bytes(nome, ma0 + 4u * i, ma + 4u * i, 4);
        }
    }
    // Only what the lot keeps. `mb0`: the memory of b before the lot, to leave out what the lot had
    // nothing to do with; null: all of it.
    void mantidos(const VU1State &a, const uint8_t *ma, const VU1State &b, const uint8_t *mb, Familia f, Lote l, const uint8_t *mb0)
    {
        char nome[40];
        for (int r = 0; r < 32; ++r)
            for (int c = 0; c < 4; ++c)
                if (ficaVf(f, r, c) && std::memcmp(&a.vf[r][c], &b.vf[r][c], 4) != 0)
                {
                    std::snprintf(nome, sizeof nome, "kept vf%d.%c", r, "xyzw"[c]);
                    bytes(nome, &a.vf[r][c], &b.vf[r][c], 4);
                }
        for (int r = 0; r < 16; ++r)
            if (ficaVi(f, r))
            {
                std::snprintf(nome, sizeof nome, "kept vi%d", r);
                valor(nome, uint32_t(a.vi[r]) & 0xFFFFu, uint32_t(b.vi[r]) & 0xFFFFu);
            }
        valor("kept clip flags", a.clip, b.clip);
        if (ficaI(f)) bytes("kept i", &a.i, &b.i, 4);
        for (uint32_t i = 0; i < 4096u && campo[0] == '\0'; ++i)
        {
            bool doLote;
            if (std::memcmp(ma + 4u * i, mb + 4u * i, 4) == 0 || !fica(f, b, l, i >> 2, i & 3u, doLote) || (mb0 && !doLote && std::memcmp(mb0 + 4u * i, mb + 4u * i, 4) == 0))
                continue;
            std::snprintf(nome, sizeof nome, "kept memory, qword %u.%c", i >> 2, "xyzw"[i & 3u]);
            bytes(nome, ma + 4u * i, mb + 4u * i, 4);
        }
    }
#endif
};
static void hleConfere(const Diferenca &d, const char *programa, const VU1State &s, size_t pacotes)
{
    Estatistica &st = g_hleStats;
    st.pacotes += pacotes;
    ++st.verificados;
    if (d.campo[0] != '\0' && ++st.diferentes <= 20u)
        std::fprintf(stderr, "[vu-hle] mismatch #%llu: program %s N=%u TOP=%u: %s\n", static_cast<unsigned long long>(st.diferentes), programa, s.itop, s.top, d.campo);
    if ((st.verificados & 0x3FFFu) == 0u)
        st.imprime(true);
}

// PS2X_VU_HLE_VERIFY=2. The VU1 of the game is one, so is this. What VIF or the EE wrote between two runs is found by
// comparing with what the last run left, and goes to both sides; a write of the value that was already there cannot be
// seen, but where the two sides differ there is garbage on the side of the game, which nobody writes.
struct VU1Interpreter::HleCheck::Paralela
{
    const VU1Interpreter *dono = nullptr;
    VU1Interpreter vu{Unit::VU1}; // the recompiled side
    std::vector<uint8_t> mem, memDepois;
    VU1State depois; // the side of the game, when its last run ended (memDepois: its memory)
    VU1State antes, antesJogo; // both sides, when this run began, and their memory
    std::vector<uint8_t> memAntes, memAntesJogo;
    uint64_t cota = 0, comeco = 0, lixo = 88172645463325252ull;
    XgkickSink tapAnterior = nullptr;
    void *contextoAnterior = nullptr;
    HleCheck jogo; // the packets of both sides
    bool emCurso = false, comparavel = false, sujo = false;

    static Paralela &unica()
    {
        static const std::unique_ptr<Paralela> p = std::make_unique<Paralela>();
        return *p;
    }
    // False: `v` is the recompiled side itself, which must take no lot.
    static bool comeca(VU1Interpreter &v, const uint8_t *data, uint64_t budgetEnd)
    {
        Paralela &p = unica();
        if (&v == &p.vu)
            return false;
        g_hleStats.paralelo = true;
        const bool pendente = v.pipelinesPending() || v.m_state.branchPending || v.m_state.ebit || budgetEnd <= v.m_cycle;
        if (p.dono != &v || p.mem.empty())
        {
            p.dono = &v;
            p.mem.assign(data, data + 16384);
            p.vu.m_state = v.m_state;
            p.sujo = false;
        }
        else
        {
            const auto passa = [](void *para, const void *agora, const void *antes, size_t bytes)
            {
                for (size_t i = 0; i + 4u <= bytes; i += 4u)
                    if (std::memcmp(static_cast<const uint8_t *>(agora) + i, static_cast<const uint8_t *>(antes) + i, 4) != 0)
                        std::memcpy(static_cast<uint8_t *>(para) + i, static_cast<const uint8_t *>(agora) + i, 4);
            };
            passa(p.mem.data(), data, p.memDepois.data(), 16384);
            passa(&p.vu.m_state, &v.m_state, &p.depois, sizeof(VU1State));
        }
        const VU1State s = p.vu.m_state;
        p.vu.prepareReplay(s);
        VU1State &t = p.vu.m_state;
        t.pc = v.m_state.pc; t.top = v.m_state.top; t.itop = v.m_state.itop;
        t.ebit = v.m_state.ebit; t.branchPending = v.m_state.branchPending; t.haltAfterDelaySlot = v.m_state.haltAfterDelaySlot;
        t.dBitEnabled = v.m_state.dBitEnabled; t.tBitEnabled = v.m_state.tBitEnabled; t.stoppedByD = v.m_state.stoppedByD; t.stoppedByT = v.m_state.stoppedByT;
        p.vu.m_workingClip = t.clip;
        p.antes = t; p.memAntes = p.mem;
        p.antesJogo = v.m_state; p.memAntesJogo.assign(data, data + 16384);
        p.vu.m_cycle = v.m_cycle;
        p.cota = budgetEnd - v.m_cycle;
        p.comeco = v.m_cycle;
        p.comparavel = !pendente;
        p.jogo.real.motor = &v;
        p.jogo.real.pacotes.clear();
        p.tapAnterior = v.m_xgkickTap;
        p.contextoAnterior = v.m_xgkickTapContext;
        p.jogo.tapAnterior = p.tapAnterior;
        p.jogo.contextoAnterior = p.contextoAnterior;
        v.m_xgkickTap = &HleCheck::observa;
        v.m_xgkickTapContext = &p.jogo;
        g_caminho = Traduzido;
        p.emCurso = true;
        return true;
    }
    // Any 32 bits: a write of the game would hardly repeat them, and so shows up.
    uint32_t sorteia() { lixo ^= lixo << 13; lixo ^= lixo >> 7; lixo ^= lixo << 17; return uint32_t(lixo >> 20); }
    // For the registers, which nobody but the programs writes: as often as not a value that no limit hides.
    uint32_t extremo()
    {
        static constexpr uint32_t k[8] = {0x7F7FFFFFu, 0xFF7FFFFFu, 0x4B800000u, 0xCB800000u, 0x3F800000u, 0xBF800000u, 0u, 0x80000000u};
        const uint32_t v = sorteia();
        return v & 1u ? k[v >> 1 & 7u] : v;
    }
#if defined(PS2X_VU1_HLE_DRAW)
    // Garbage on the side of the game, in what the recompiled lot wrote and the native one does not promise to keep.
    void suja(VU1Interpreter &v, uint8_t *data, Familia f, Lote l)
    {
        VU1State &s = v.m_state;
        const VU1State &r = vu.m_state;
        const auto poe = [this](void *onde, const void *era, const void *ficou, bool registrador = true)
        {
            if (std::memcmp(era, ficou, 4) == 0)
                return;
            const uint32_t l = registrador ? extremo() : sorteia();
            std::memcpy(onde, &l, 4);
        };
        for (uint32_t i = 0; i < 4096u; ++i)
            if (bool doLote; !fica(f, s, l, i >> 2, i & 3u, doLote))
                poe(data + 4u * i, memAntes.data() + 4u * i, mem.data() + 4u * i, false);
        for (int k = 0; k < 32; ++k)
            for (int c = 0; c < 4; ++c)
                if (!ficaVf(f, k, c))
                    poe(&s.vf[k][c], &antes.vf[k][c], &r.vf[k][c]);
        for (int k = 0; k < 16; ++k)
            if (!ficaVi(f, k) && antes.vi[k] != r.vi[k])
                s.vi[k] = int32_t(sorteia() & 0xFFFFu);
        for (int c = 0; c < 4; ++c)
            poe(&s.acc[c], &antes.acc[c], &r.acc[c]);
        poe(&s.q, &antes.q, &r.q);
        poe(&s.p, &antes.p, &r.p);
        if (!ficaI(f)) poe(&s.i, &antes.i, &r.i);
        s.mac = sorteia() & 0xFFFFu;
        s.status = sorteia() & 0xFFFu;
        sujo = true;
    }
#endif
    // Where a word of the packets that differs came from: garbage hardly repeats, so the register or the word of memory
    // that held it before the run tells what the program read. "ignored" counts the fourth words of ST (GS does not read).
    void origem() const
    {
        const auto &pn = jogo.real.pacotes, &pr = jogo.nativo.pacotes;
        if (pn.empty() || pn.size() != pr.size())
            return;
        size_t ignoradas = 0, outras = 0;
        for (size_t i = 0; i < pn.size(); ++i)
        {
            const std::vector<uint8_t> &x = pn[i].bytes, &y = pr[i].bytes;
            if (x.size() != y.size() || x.size() < 16u)
                return;
            uint32_t tag[4];
            std::memcpy(tag, x.data(), 16);
            const uint32_t nreg = tag[1] >> 28 ? tag[1] >> 28 : 16u, n = (tag[0] & 0x7FFFu) * nreg;
            const bool packed = (tag[1] >> 26 & 3u) == 0u;
            for (size_t k = 0; k + 4u <= x.size(); k += 4u)
            {
                if (std::memcmp(&x[k], &y[k], 4) == 0)
                    continue;
                const uint32_t q = uint32_t(k >> 4), r = q ? (q - 1u) % nreg : 0u;
                const uint32_t reg = tag[2 + (r >> 3)] >> (4u * (r & 7u)) & 15u;
                const bool st = packed && q >= 1u && q <= n && reg == 2u && (k >> 2 & 3u) == 3u;
                ++(st ? ignoradas : outras);
                if (ignoradas + outras > 3u)
                    continue;
                uint32_t v, w;
                std::memcpy(&v, &x[k], 4); std::memcpy(&w, &y[k], 4);
                std::fprintf(stderr, "[vu-hle] origin: packet %zu qword %u.%c reg %u pc 0x%x game %08x recompiled %08x:", i, q, "xyzw"[k >> 2 & 3u], reg, antesJogo.pc, v, w);
                for (int f = 0; f < 32; ++f)
                    for (int c = 0; c < 4; ++c)
                        if (std::memcmp(&antesJogo.vf[f][c], &v, 4) == 0)
                            std::fprintf(stderr, " vf%d.%c", f, "xyzw"[c]);
                for (uint32_t m = 0; m < 4096u; ++m)
                    if (std::memcmp(&memAntesJogo[4u * m], &v, 4) == 0 && v != 0u)
                        std::fprintf(stderr, " mem %u.%c", m >> 2, "xyzw"[m & 3u]);
                std::fprintf(stderr, "\n");
            }
        }
        uint32_t entradas = 0;
        for (uint32_t m = 0; m < 4096u; ++m)
        {
            uint32_t a, b;
            std::memcpy(&a, &memAntesJogo[4u * m], 4); std::memcpy(&b, &memAntes[4u * m], 4);
            if (a != b && ++entradas <= 24u)
                std::fprintf(stderr, "[vu-hle] origin: input %u.%c game %08x recompiled %08x\n", m >> 2, "xyzw"[m & 3u], a, b);
        }
        std::fprintf(stderr, "[vu-hle] origin: %u words of memory differed before the run\n", entradas);
        std::fprintf(stderr, "[vu-hle] origin: %zu ignored words and %zu others differ\n", ignoradas, outras);
    }
    // The recompiled run again, one register at a time taken from the side of the game: which of them changes a packet.
    void registrador(VU1Interpreter &v, uint8_t *code, uint32_t codeSize)
    {
        const auto roda = [&](const VU1State &s, std::vector<uint8_t> m)
        {
            Lista l;
            l.motor = &vu;
            vu.prepareReplay(s);
            vu.m_state = s;
            vu.m_workingClip = s.clip;
            vu.m_cycle = comeco;
            vu.setXgkickSink(&HleCheck::anota, &l);
            vu.run(code, codeSize, m.data(), 16384u, *v.m_activeGs, nullptr, uint32_t(cota));
            vu.setXgkickSink(nullptr, nullptr);
            std::vector<std::vector<uint8_t>> r;
            for (const Pacote &q : l.pacotes)
                r.push_back(semIgnoradas(q.bytes));
            return r;
        };
        const auto certo = roda(antes, memAntes);
        VU1State todos = antes;
        constexpr size_t kPalavras = offsetof(VU1State, cycles) / 4u, kPc = offsetof(VU1State, pc) / 4u;
        std::memcpy(&todos, &antesJogo, kPalavras * 4u);
        std::fprintf(stderr, "[vu-hle] origin: memory of the game changes it: %d, its registers: %d\n", roda(antes, memAntesJogo) != certo, roda(todos, memAntes) != certo);
        for (size_t k = 0; k < kPalavras; ++k)
        {
            uint32_t a, b;
            std::memcpy(&a, reinterpret_cast<const uint8_t *>(&antesJogo) + 4u * k, 4);
            std::memcpy(&b, reinterpret_cast<const uint8_t *>(&antes) + 4u * k, 4);
            if (a == b || k == kPc)
                continue;
            VU1State s = antes;
            std::memcpy(reinterpret_cast<uint8_t *>(&s) + 4u * k, &a, 4);
            if (roda(s, memAntes) != certo)
                std::fprintf(stderr, "[vu-hle] origin: register word %zu (%s%zu.%c) game %08x recompiled %08x changes the packets\n", k, k < 128u ? "vf" : k < 144u ? "vi" : "after vi, word ", k < 128u ? k >> 2 : k < 144u ? k - 128u : k - 144u, k < 128u ? "xyzw"[k & 3u] : ' ', a, b);
        }
    }
    static void termina(VU1Interpreter &v, uint8_t *code, uint32_t codeSize, uint8_t *data)
    {
        Paralela &p = unica();
        if (&v == &p.vu || !p.emCurso)
            return;
        p.emCurso = false;
        v.m_xgkickTap = p.tapAnterior;
        v.m_xgkickTapContext = p.contextoAnterior;
        const Caminho caminho = g_caminho;
        const Familia familia = g_familia;
        Estatistica &st = g_hleStats;
        st.sujos += p.sujo;
        p.jogo.nativo.motor = &p.vu;
        p.jogo.nativo.pacotes.clear();
        p.vu.setEngine(Engine::Recompiled);
        p.vu.setXgkickSink(&HleCheck::anota, &p.jogo.nativo); // delivers nothing
        p.vu.setExternalCodeKey(v.m_analysis->hash);
        p.vu.run(code, codeSize, p.mem.data(), 16384u, *v.m_activeGs, nullptr, uint32_t(p.cota));
        bool igual = false;
        if (p.comparavel && !v.pipelinesPending() && !p.vu.pipelinesPending())
        {
            Diferenca d;
            d.pacotes(p.jogo.real.pacotes, p.jogo.nativo.pacotes);
            if (d.campo[0] != '\0' && g_hleStats.diferentes < 20u)
            {
                p.origem();
                p.registrador(v, code, codeSize);
            }
            d.valor("cycles", v.m_cycle, p.vu.m_cycle);
            d.paradas(v.m_state, p.vu.m_state);
#if defined(PS2X_VU1_HLE_DRAW)
            if (caminho != Traduzido)
                d.mantidos(v.m_state, data, p.vu.m_state, p.mem.data(), familia, lote(caminho), p.memAntes.data());
            if (caminho != Traduzido)
                d.intactos(p.antesJogo, p.memAntesJogo.data(), v.m_state, data, p.antes, p.memAntes.data(), p.vu.m_state, p.mem.data(), familia, lote(caminho));
#endif
            char programa[40];
            std::snprintf(programa, sizeof programa, "%016llx", static_cast<unsigned long long>(v.m_analysis->hash));
            if (caminho != Traduzido)
                std::snprintf(programa + 16, sizeof programa - 16, " (%s native)", kFamilia[familia]);
            hleConfere(d, programa, p.vu.m_state, p.jogo.nativo.pacotes.size());
            igual = d.campo[0] == '\0';
        }
        else
            ++st.pulados;
        if (igual)
        {
#if defined(PS2X_VU1_HLE_DRAW)
            if (caminho != Traduzido)
                p.suja(v, data, familia, lote(caminho));
#endif
            // The sides may differ now in a word that the checks skip. With garbage there, a write of the game shows up in
            // comeca() even if it repeats the value that this side had.
            static const bool cego = ligado("PS2X_VU_HLE_CEGO");
            for (uint32_t i = 0; i < 4096u && !cego; ++i)
                if (std::memcmp(data + 4u * i, p.mem.data() + 4u * i, 4) != 0)
                {
                    const uint32_t l = p.sorteia();
                    std::memcpy(data + 4u * i, &l, 4);
                }
        }
        else // start again from the side of the game, or everything after it would differ too
        {
            p.vu.m_state = v.m_state;
            p.mem.assign(data, data + 16384);
            p.sujo = false;
        }
        p.depois = v.m_state;
        p.memDepois.assign(data, data + 16384);
    }
};

bool VU1Interpreter::HleCheck::comecaParalela(VU1Interpreter &v, const uint8_t *data, uint64_t budgetEnd) { return Paralela::comeca(v, data, budgetEnd); }

// End of a run of VU1: of the recompiled run of a lot that the native path took on the shadow engine, or, side by side,
// of any program.
void VU1Interpreter::hleCompare(uint8_t *vuCode, uint32_t codeSize, uint8_t *vuData, uint32_t dataSize)
{
    if (hleVerify() == 2)
    {
        if (codeSize == 16384u && dataSize == 16384u)
            HleCheck::Paralela::termina(*this, vuCode, codeSize, vuData);
        return;
    }
    HleCheck &c = hleCheck();
    if (!c.pending)
        return;
    c.pending = false;
    m_xgkickTap = c.tapAnterior;
    m_xgkickTapContext = c.contextoAnterior;
    const VU1State &a = c.sombra->m_state, &b = m_state;
    Diferenca d;
#if defined(PS2X_VU1_HLE_DRAW)
    if (c.caminho != Traduzido)
    {
        const Familia f = static_cast<Familia>(c.family);
        d.mantidos(a, c.data.data(), b, vuData, f, lote(c.caminho), nullptr);
        d.intactos(c.antes, c.dataAntes.data(), a, c.data.data(), c.antes, c.dataAntes.data(), b, vuData, f, lote(c.caminho));
    }
    else
#endif
    {
        d.bytes("vf", a.vf, b.vf, sizeof a.vf);
        d.bytes("vi", a.vi, b.vi, sizeof a.vi);
        d.bytes("acc", a.acc, b.acc, sizeof a.acc);
        d.bytes("q", &a.q, &b.q, 4);
        d.bytes("p", &a.p, &b.p, 4);
        d.bytes("i", &a.i, &b.i, 4);
        d.valor("mac", a.mac, b.mac);
        d.valor("clip", a.clip, b.clip);
        d.valor("status", a.status & 0xC3Fu, b.status & 0xC3Fu);
        d.bytes("data memory", c.data.data(), vuData, dataSize);
    }
    d.valor("r", a.r, b.r);
    d.valor("cycles", c.sombra->m_cycle, m_cycle);
    d.paradas(a, b);
    d.pacotes(c.nativo.pacotes, c.real.pacotes);
    char programa[16];
    std::snprintf(programa, sizeof programa, "%s%s", kFamilia[c.family], c.caminho == Traduzido ? "" : " native");
    hleConfere(d, programa, b, c.real.pacotes.size());
}
#else
struct VU1Interpreter::HleCheck {};
bool VU1Interpreter::hleEnabled() { return false; }
bool VU1Interpreter::hleTry(uint32_t, uint8_t *, uint32_t, uint64_t) { return false; }
void VU1Interpreter::hleCompare(uint8_t *, uint32_t, uint8_t *, uint32_t) {}
int VU1Interpreter::hleRun(int, uint8_t *, uint64_t) { return 0; }
uint64_t VU1Interpreter::hleKick(VU1Interpreter &, uint64_t cycle, uint32_t) { return cycle; }
#endif
