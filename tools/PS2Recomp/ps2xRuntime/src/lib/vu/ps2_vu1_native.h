#pragma once
// Included by ps2_vu1_hle.cpp, inside its namespace: uses hFin(), hFtoi(), hW()... of that file. MalhaL: the unlit meshes.
// MalhaC: the characters. MalhaD: the unlit meshes that have lights after all. MalhaN: triangles already on the screen.
// MalhaP: the lit passes of the rooms.
//
// Unlit strip meshes of the game (the "L" program of VU1), in plain C++: read the mesh, transform, test against the
// screen volume, cull, project, fog and hand the vertices over as one GIF packet. Nothing of the VU is simulated.
//
// INPUT
//   matrix    columns X, Y, Z, T (vf28..31). Only x, y and w are used: the depth is a function of w.
//   screen    centre x, y, z and the least fog (vf2); depth per 1/w (vf31.z)
//   constants q1014 fog slope and distance, q1018 GIF tag, q1019 colour scale, q1021/q1022 screen volume
//   vertices  N of 4 qwords from TOP: position, (s, t), colour as integers, (normal, not read here)
// OUTPUT
//   one PACKED packet: tag, then (s/w, t/w, 1/w), colour, (x, y, z, fog | no-draw bit) per vertex
// WHAT THE REST OF THE GAME READS AFTER THE LOT, and is therefore kept
//   the matrix, the screen centre and depth (vf2, vf28..31), vi15, pc, the clip flags, and
//   vi13/vi14 (the two output buffers, swapped when a packet goes out), the tag in both buffers, and the transformed
//   positions left over the mesh: with an odd N the next lot of the same TOP also tests the vertex after its last one,
//   which is what an older lot left there.
//   The fourth word of the texture coordinates, which the GS ignores: the buffers of the programs share their memory, and
//   those words are read there as w of a vertex after the mesh, which goes to the clip flags, or as w of a bone. It is
//   what a register had: q977.w for even vertices and vf10.w for odd ones (second material: vf7.w and q977.w). So
//   vf7.w and vf10.w are kept too, by all the programs of this file, and so are the colours and the no-draw word over
//   the mesh, from which the characters take theirs.
//   vf14.z, by all: the near plane of a cut leaves it as z of the scratch, and other lots read that memory.
//   The x of the weights in that scratch is written, but it is not what the original leaves; `manchas` says which words
//   those are, until something is written over them.
// WHAT IS NOT KEPT (other registers, flags) keeps the value it had before the lot: nothing is
//   written that the original does not write. The room after the packet matters: the programs of the characters write
//   only three words of their texture coordinates, and send out the fourth that an older packet left in the buffer.
//
// A second material (q1023.y = 0x22a, from 1023.x = 9; the function tela()): no test against the screen volume, faces culled
//   on the screen, and the least fog is q1014.w * q1014.z. The mesh and the clip flags stay as they were; vf10.w is the
//   fog of the vertex after the last pair.
//
// Loose triangles (q1023.y = 0x59e, from 1023.x = 14 or 15; the functions ...Lista()): N is a multiple of 3, and one triangle
//   is one of the mesh and not of a strip. Test, projection and packet are the same, with q1023.z added to the sign that says
//   which side a triangle shows. A cut lot sends the triangles that no plane cuts as they are and the others as fans, by the
//   scratch after the packet, and of what the test and the cut leave there the same words are kept as for a strip. Refused: with lights.
//
// Rounding: toward zero, denormals as zero (the caller's mode), and every sum in the order of the original.
enum class Lote { Fora, Cortado, Descartado, Desenhado };

// The first run of a mesh starts at 0, with a setup that prepara() stands for: the code of 0..fim, summed like the one of
// kPrograma. L, P1..P4, S, C1 and C2.
struct Inicio { uint32_t fim; uint64_t soma; };
constexpr Inicio kInicio[8] = {{0x190u, 0xe05a91964a2757bfull}, {0x88u, 0x0b9c871c6e38c927ull}, {0x90u, 0x465a92355649e70dull},
                               {0x88u, 0x8f775d7a4c4d3cabull}, {0x88u, 0xf819bcd50d3f097full}, {0x130u, 0xb5da725fd8eb8295ull},
                               {0x1a8u, 0x4f7c48d365fbe802ull}, {0x190u, 0xe94e07e3368f262eull}};
// The part that P1..P4, S, C1 and C2 share: the matrix from q1008..1011 (registers `r`: X, Y, Z, translation) and the screen centre from
// q1016 and q1017, in pixels of the screen (q1015). Not z of X, Y and Z, nor w of the centre.
inline float semDenormal(float v) { uint32_t b; std::memcpy(&b, &v, 4); if ((b & 0x7F800000u) == 0u) b &= 0x80000000u; std::memcpy(&v, &b, 4); return v; }
inline __m128 hFinQ(const float *D, uint32_t q) { return hFin(_mm_loadu_ps(D + 4u * q)); }
inline void preparaTela(VU1State &s, const float *D, const int (&r)[4], int centro)
{
    const __m128 pixel = hFinQ(D, 1015u), meio = _mm_set1_ps(0.5f);
    for (uint32_t c = 0; c < 4u; ++c) // the origin goes to the corner, half a unit of w away; then the scale
    {
        const __m128 v = _mm_loadu_ps(D + 4u * (1008u + c)), f = hFin(v), w = _mm_shuffle_ps(f, f, 0xFF);
        float *const d = s.vf[r[c]];
        _mm_storel_pi(reinterpret_cast<__m64 *>(d), _mm_mul_ps(_mm_sub_ps(f, _mm_mul_ps(w, meio)), pixel));
        std::memcpy(d + 3, D + 4u * (1008u + c) + 3u, 4);
    }
    s.vf[r[3]][2] = semDenormal(hS(pixel, 2)); // times 1
    _mm_storel_pi(reinterpret_cast<__m64 *>(s.vf[centro]), _mm_add_ps(hFinQ(D, 1016u), hFinQ(D, 1017u)));
    std::memcpy(&s.vf[centro][2], D + 4u * 1016u + 2u, 4);
}

// The most cycles that a triangle cut by `planos` planes takes: each plane adds a vertex at most, and goes around the polygon.
constexpr uint32_t tetoDoTriangulo(uint32_t planos, uint32_t triangulo, uint32_t plano, uint32_t aresta, uint32_t vertice)
{
    uint32_t t = triangulo + vertice * (3u + planos);
    for (uint32_t i = 0; i < planos; ++i) t += plano + aresta * (3u + i);
    return t;
}

struct MalhaL
{
    static constexpr uint32_t kMax = 68u; // vertices
    // The fourth word of a texture coordinate, which the GS does not read, is whatever a register held. Two other
    // programs send out what this one left there: bbf34f0a vf7.w, loaded from an old no-draw word, and 325f89bb vf15.w.
    // A third one sends the no-draw words left over the mesh. true: keep that chain, byte by byte, as far as it is known;
    // false: leave it, and the checks skip that word of the packets and nothing else.
    alignas(16) float x[kMax + 8], y[kMax + 8], w[kMax + 8], corte[kMax + 8];
    uint8_t sai[kMax + 8]; // cut lots: the planes that each vertex is outside of, as in the clip flags

    static __m128 todos(__m128 v, int c) { return c == 0 ? _mm_shuffle_ps(v, v, 0x00) : c == 1 ? _mm_shuffle_ps(v, v, 0x55) : c == 2 ? _mm_shuffle_ps(v, v, 0xAA) : _mm_shuffle_ps(v, v, 0xFF); }
    static __m128 qw(const float *D, uint32_t q) { return hFin(_mm_loadu_ps(D + 4u * q)); }

    // Clip-space positions of the M vertices, four at a time, and where the strip is: all of it outside one plane, all
    // of it inside, or cut.
    Lote transforma(const VU1State &s, const float *D, uint32_t top, uint32_t M)
    {
        return transforma(s, D, M, [p = D + 4u * top, M](uint32_t i, __m128 &a, __m128 &b, __m128 &c)
        {
            const float *const q = p + 16u * i;
            a = _mm_loadu_ps(q); b = _mm_loadu_ps(q + 16); c = _mm_loadu_ps(q + 32);
            __m128 d = _mm_loadu_ps(q + 48);
            if (i + 4u > M) { c = a; d = b; } // M is even: repeat the last two
            _MM_TRANSPOSE4_PS(a, b, c, d);
        });
    }
    // `fonte(i, X, Y, Z)`: vertices i..i+3, by columns.
    template <class Fonte> Lote transforma(const VU1State &s, const float *D, uint32_t M, Fonte &&fonte)
    {
        const __m128 mx = hFin(_mm_loadu_ps(s.vf[28])), my = hFin(_mm_loadu_ps(s.vf[29])), mz = hFin(_mm_loadu_ps(s.vf[30]));
        const __m128 mt = _mm_add_ps(hFin(_mm_loadu_ps(s.vf[31])), _mm_setzero_ps());
        const __m128 xx = todos(mx, 0), xy = todos(mx, 1), xw = todos(mx, 3), yx = todos(my, 0), yy = todos(my, 1), yw = todos(my, 3);
        const __m128 zx = todos(mz, 0), zy = todos(mz, 1), zw = todos(mz, 3), tx = todos(mt, 0), ty = todos(mt, 1), tw = todos(mt, 3);
        const __m128 c21 = qw(D, 1021), c22 = qw(D, 1022), lx = todos(c21, 1), ly = todos(c22, 1), lz = todos(c22, 2), oz = todos(c21, 2);
        const __m128 sinal = _mm_set1_ps(-0.0f);
        __m128 dentro[6], fora[6];
        for (int k = 0; k < 6; ++k) { dentro[k] = _mm_castsi128_ps(_mm_set1_epi32(-1)); fora[k] = _mm_setzero_ps(); }
        for (uint32_t i = 0; i < M; i += 4)
        {
            __m128 a, b, c;
            fonte(i, a, b, c);
            a = hFin(a); b = hFin(b); c = hFin(c);
            const auto linha = [&](__m128 cx, __m128 cy, __m128 cz, __m128 ct) { return _mm_add_ps(_mm_add_ps(_mm_add_ps(ct, _mm_mul_ps(cx, a)), _mm_mul_ps(cy, b)), _mm_mul_ps(cz, c)); };
            const __m128 X = linha(xx, yx, zx, tx), Y = linha(xy, yy, zy, ty), W = linha(xw, yw, zw, tw);
            _mm_store_ps(x + i, X); _mm_store_ps(y + i, Y); _mm_store_ps(w + i, W);
            const __m128 mais = _mm_andnot_ps(sinal, W), menos = _mm_or_ps(sinal, W);
            const __m128 px = _mm_mul_ps(X, lx), py = _mm_mul_ps(Y, ly), pz = _mm_add_ps(oz, _mm_mul_ps(lz, W));
            const __m128 f[6] = {_mm_cmpgt_ps(px, mais), _mm_cmplt_ps(px, menos), _mm_cmpgt_ps(py, mais), _mm_cmplt_ps(py, menos), _mm_cmpgt_ps(pz, mais), _mm_cmplt_ps(pz, menos)};
            for (int k = 0; k < 6; ++k) { dentro[k] = _mm_and_ps(dentro[k], f[k]); fora[k] = _mm_or_ps(fora[k], f[k]); }
        }
        __m128 algum = _mm_setzero_ps();
        for (int k = 0; k < 6; ++k)
        {
            if (_mm_movemask_ps(dentro[k]) == 15) return Lote::Descartado;
            algum = _mm_or_ps(algum, fora[k]);
        }
        return _mm_movemask_ps(algum) ? Lote::Cortado : Lote::Desenhado;
    }

    // For a cut strip: fills `sai`, and the most cycles that its triangles can take, `folga` at least if they may not fit; too
    // many if the scratch of one does not fit in `espaco` qwords.
    uint32_t cruzam(const float *D, uint32_t N, uint32_t folga, uint32_t espaco = kCorte.folga)
    {
        lados(D, N);
        const auto vertice = [&](uint32_t v) { return _mm_setr_ps(x[v], y[v], w[v], w[v]); };
        uint32_t t = 0;
        for (uint32_t i = 2; i < N; ++i)
        {
            const uint32_t algum = sai[i - 2] | sai[i - 1] | sai[i];
            if ((algum & 48u) == 48u && !cabe(D, vertice(i - 2), vertice(i - 1), vertice(i), uint32_t(sai[i - 2]) << 12 | uint32_t(sai[i - 1]) << 6 | sai[i], espaco))
                return ~0u >> 1;
            t += teto(algum); // also when it is outside: that shows after some planes
        }
        return t <= folga ? t : exato(D, N, folga, sai, vertice);
    }
    void lados(const float *D, uint32_t N)
    {
        const __m128 c21 = qw(D, 1021), c22 = qw(D, 1022), lx = todos(c21, 1), ly = todos(c22, 1), lz = todos(c22, 2), oz = todos(c21, 2), sinal = _mm_set1_ps(-0.0f);
        for (uint32_t i = 0; i < N; i += 4)
        {
            const __m128 W = _mm_load_ps(w + i), mais = _mm_andnot_ps(sinal, W), menos = _mm_or_ps(sinal, W);
            const __m128 px = _mm_mul_ps(_mm_load_ps(x + i), lx), py = _mm_mul_ps(_mm_load_ps(y + i), ly), pz = _mm_add_ps(oz, _mm_mul_ps(lz, W));
            const auto b = [](__m128 m, int v) { return _mm_and_si128(_mm_castps_si128(m), _mm_set1_epi32(v)); };
            __m128i t = _mm_or_si128(_mm_or_si128(b(_mm_cmpgt_ps(px, mais), 1), b(_mm_cmplt_ps(px, menos), 2)), _mm_or_si128(b(_mm_cmpgt_ps(py, mais), 4), b(_mm_cmplt_ps(py, menos), 8)));
            t = _mm_or_si128(t, _mm_or_si128(b(_mm_cmpgt_ps(pz, mais), 16), b(_mm_cmplt_ps(pz, menos), 32)));
            t = _mm_packus_epi16(_mm_packs_epi32(t, t), t);
            const int v = _mm_cvtsi128_si32(t);
            std::memcpy(sai + i, &v, 4);
        }
    }

    // Which vertices close a triangle that faces away: 2048 (the no-draw bit, once in 12.4 fixed point) or 0. The two
    // triangles of a pair of vertices share one cross product, so that the rounding is the one of the original.
    void faces(uint32_t M)
    {
        const __m128 bit = _mm_set1_ps(2048.0f), sinal = _mm_castsi128_ps(_mm_set1_epi32(int(0x80000000u)));
        corte[0] = corte[1] = 0.0f;
        const auto pares = [](const float *v, __m128 &par, __m128 &impar) { const __m128 a = _mm_loadu_ps(v), b = _mm_loadu_ps(v + 4); par = _mm_shuffle_ps(a, b, 0x88); impar = _mm_shuffle_ps(a, b, 0xDD); };
        for (uint32_t i = 2; i < M; i += 8)
        {
            __m128 ax, bx, cx, dx, ay, by, cy, dy, aw, bw, cw, dw; // vertices i-2, i-1, i, i+1 of four pairs
            pares(x + i - 2, ax, bx); pares(y + i - 2, ay, by); pares(w + i - 2, aw, bw);
            pares(x + i, cx, dx); pares(y + i, cy, dy); pares(w + i, cw, dw);
            const __m128 nx = _mm_sub_ps(_mm_mul_ps(cy, bw), _mm_mul_ps(by, cw));
            const __m128 ny = _mm_sub_ps(_mm_mul_ps(cw, bx), _mm_mul_ps(bw, cx));
            const __m128 nz = _mm_sub_ps(_mm_mul_ps(cx, by), _mm_mul_ps(bx, cy));
            const __m128 par = _mm_add_ps(_mm_add_ps(_mm_mul_ps(nz, aw), _mm_mul_ps(nx, ax)), _mm_mul_ps(ny, ay));
            const __m128 impar = _mm_add_ps(_mm_add_ps(_mm_mul_ps(nz, dw), _mm_mul_ps(nx, dx)), _mm_mul_ps(ny, dy));
            const __m128 np = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(_mm_and_ps(par, sinal)), 31)), ni = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(_mm_and_ps(impar, sinal)), 31));
            const __m128 vp = _mm_and_ps(np, bit), vi = _mm_andnot_ps(ni, bit);
            _mm_storeu_ps(corte + i, _mm_unpacklo_ps(vp, vi));
            _mm_storeu_ps(corte + i + 4, _mm_unpackhi_ps(vp, vi));
        }
    }

    // What the next lot may read: the transformed positions, over the mesh; and the no-draw word.
    void deixa(float *D, uint32_t top, uint32_t M) const
    {
        float *p = D + 4u * top;
        for (uint32_t i = 0; i < M; i += 2, p += 32)
        {
            const __m128 X = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i *>(x + i))), Y = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i *>(y + i))), W = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i *>(w + i)));
            const __m128 xy = _mm_unpacklo_ps(X, Y), ww = _mm_unpacklo_ps(W, W);
            _mm_storeu_ps(p, _mm_movelh_ps(xy, ww));
            _mm_storeu_ps(p + 16, _mm_movehl_ps(ww, xy));
            for (uint32_t k = 0; k < 2; ++k) { const uint32_t c = corte[i + k] != 0.0f ? 0x8000u : 0u; std::memcpy(p + 16u * k + 7u, &c, 4); }
        }
    }

    // The colours over the mesh, as the program leaves them: scaled, in groups of four vertices. The lights of the characters
    // read the fourth word of some after a shorter mesh of theirs, and send it out.
    static void deixaCores(float *D, uint32_t top, uint32_t N)
    {
        const __m128 escala = qw(D, 1019);
        float *p = D + 4u * (top + 2u);
        for (uint32_t i = 0; i < ((N + 3u) & ~3u); ++i, p += 16)
            _mm_storeu_ps(p, _mm_mul_ps(_mm_cvtepi32_ps(_mm_loadu_si128(reinterpret_cast<const __m128i *>(p))), escala));
    }
    // The clip flags, which a few programs read when they start (they decide the no-draw bit of a first vertex, that draws
    // nothing either way): those of the last four vertices.
    uint32_t recorte(const float *D, uint32_t M) const
    {
        const __m128 c21 = qw(D, 1021), c22 = qw(D, 1022), sinal = _mm_set1_ps(-0.0f), W = _mm_loadu_ps(w + M - 4u), mais = _mm_andnot_ps(sinal, W), menos = _mm_or_ps(sinal, W);
        const __m128 f[3] = {_mm_mul_ps(_mm_loadu_ps(x + M - 4u), todos(c21, 1)), _mm_mul_ps(_mm_loadu_ps(y + M - 4u), todos(c22, 1)), _mm_add_ps(todos(c21, 2), _mm_mul_ps(todos(c22, 2), W))};
        uint32_t clip = 0;
        for (uint32_t k = 0; k < 3u; ++k)
        {
            const uint32_t a = uint32_t(_mm_movemask_ps(_mm_cmpgt_ps(f[k], mais))), b = uint32_t(_mm_movemask_ps(_mm_cmplt_ps(f[k], menos)));
            for (uint32_t i = 0; i < 4u; ++i)
                clip |= ((a >> i & 1u) | (b >> i & 1u) << 1) << (2u * k + 6u * (3u - i));
        }
        return clip;
    }

    // A colour of the mesh times q1019, or `prontas`: it was left so.
    template <bool prontas> static __m128 corDa(const float *p, __m128 escala)
    {
        if constexpr (prontas) return hFin(_mm_loadu_ps(p));
        else return _mm_mul_ps(_mm_cvtepi32_ps(_mm_loadu_si128(reinterpret_cast<const __m128i *>(p))), escala);
    }
    // The packet at qword `saida`. Whole groups of four: up to three vertices of slack after the last one.
    template <bool prontas = false> void escreve(const VU1State &s, float *D, uint32_t top, uint32_t N, uint32_t saida) const
    {
        const __m128 centro = _mm_add_ps(hFin(_mm_loadu_ps(s.vf[2])), _mm_setzero_ps()), nevoa = qw(D, 1014), escala = qw(D, 1019), um = _mm_set1_ps(1.0f);
        const __m128 ox = todos(centro, 0), oy = todos(centro, 1), oz = todos(centro, 2), minimo = todos(hNorm(_mm_loadu_ps(s.vf[2])), 3), maximo = _mm_set1_ps(255.0f);
        const __m128 pz = _mm_add_ps(_mm_setzero_ps(), todos(hFin(_mm_loadu_ps(s.vf[31])), 2)), fk = todos(nevoa, 2), f0 = _mm_sub_ps(todos(centro, 3), _mm_mul_ps(todos(nevoa, 3), fk));
        const __m128 resto = _mm_castsi128_ps(_mm_setr_epi32(int(hW(D, 977, 3)), int(bits(s.vf[10][3])), int(hW(D, 977, 3)), int(bits(s.vf[10][3]))));
        const float *v = D + 4u * top;
        float *p = D + 4u * (saida + 1u);
        for (uint32_t i = 0; i < N; i += 4, v += 64, p += 48)
        {
            const __m128 W = _mm_load_ps(w + i), Q = hFin(_mm_div_ps(um, W));
            __m128 a = _mm_loadu_ps(v + 4), b = _mm_loadu_ps(v + 20), c = _mm_loadu_ps(v + 36), d = _mm_loadu_ps(v + 52);
            const __m128 ab = _mm_unpacklo_ps(a, b), cd = _mm_unpacklo_ps(c, d);
            a = _mm_mul_ps(hFin(_mm_movelh_ps(ab, cd)), Q); b = _mm_mul_ps(hFin(_mm_movehl_ps(cd, ab)), Q); c = Q; d = resto;
            _MM_TRANSPOSE4_PS(a, b, c, d);
            _mm_storeu_ps(p, a); _mm_storeu_ps(p + 12, b); _mm_storeu_ps(p + 24, c); _mm_storeu_ps(p + 36, d);
            for (int k = 0; k < 4; ++k)
                _mm_storeu_ps(p + 12 * k + 4, hFtoi(corDa<prontas>(v + 16 * k + 8, escala), 1.0f));
            __m128 X = _mm_add_ps(ox, _mm_mul_ps(_mm_load_ps(x + i), Q)), Y = _mm_add_ps(oy, _mm_mul_ps(_mm_load_ps(y + i), Q)), Z = _mm_add_ps(oz, _mm_mul_ps(pz, Q));
            __m128 F = _mm_add_ps(f0, _mm_mul_ps(W, fk));
            F = _mm_add_ps(_mm_min_ps(_mm_max_ps(F, minimo), maximo), _mm_load_ps(corte + i));
            X = hFtoi(X, 16.0f); Y = hFtoi(Y, 16.0f); Z = hFtoi(Z, 16.0f); F = hFtoi(F, 16.0f);
            _MM_TRANSPOSE4_PS(X, Y, Z, F);
            _mm_storeu_ps(p + 8, X); _mm_storeu_ps(p + 20, Y); _mm_storeu_ps(p + 32, Z); _mm_storeu_ps(p + 44, F);
        }
    }
    // Not `v * 1.0f`: the compiler takes that for v.
    static uint32_t bits(float v) { uint32_t b; std::memcpy(&b, &v, 4); return b; }
    // vf15.w, which the program of the corridor sends out. Drawn: the last no-draw word it converted, as a 28.4 fixed-point number. Discarded: w of the
    // vertex after the mesh, already transformed for a pair that did not come.
    static void resto(VU1State &s, const float *D, uint32_t top, uint32_t N, bool desenhado)
    {
        const uint32_t M = N + (N & 1u);
        __m128 v;
        if (desenhado)
            v = _mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtsi32_si128(int(hW(D, top + 4u * (N & ~1u) + 1u, 3)))), _mm_set1_ps(0.0625f));
        else
        {
            const __m128 q = qw(D, top + 4u * M);
            const auto coluna = [&s](int c) { return todos(hFin(_mm_loadu_ps(s.vf[c])), 3); };
            v = _mm_add_ps(coluna(31), _mm_setzero_ps());
            for (int c = 0; c < 3; ++c)
                v = _mm_add_ps(v, _mm_mul_ps(coluna(28 + c), todos(q, c)));
        }
        _mm_store_ss(&s.vf[15][3], v);
    }
    static void etiqueta(float *D, uint32_t q) { std::memcpy(D + 4u * q + 1u, D + 4u * 1018u + 1u, 12); }

    // The first run of a mesh: matrix and screen centre from q1008..1017, in pixels of the screen. The state goes to
    // `comeco` until the lot is accepted.
    VU1State comeco;
    static constexpr uint64_t kPreparo = 20; // its cycles; one more with the second material
    bool prepara(const VU1State &s, const float *D)
    {
        if (!naTela(s, D) && (hW(D, 1023, 0) & 0xAu) != 0xAu) // the materials of the lots covered here
            return false;
        comeco = s;
        const __m128 pixel = qw(D, 1015), meio = _mm_set1_ps(0.5f);
        const float fundo = semDenormal(hS(pixel, 2));
        for (int c = 0; c < 4; ++c) // the origin goes to the corner, half a unit of w away; then the scale
        {
            const __m128 v = _mm_loadu_ps(D + 4u * (1008u + uint32_t(c))), f = hFin(v), canto = _mm_mul_ps(_mm_sub_ps(f, _mm_mul_ps(todos(f, 3), meio)), pixel);
            __m128 z = _mm_unpackhi_ps(c == 3 ? _mm_set1_ps(fundo) : _mm_setzero_ps(), v); // z z w: only the last column has a depth
            z = _mm_shuffle_ps(z, v, _MM_SHUFFLE(3, 3, 0, 0));
            _mm_storeu_ps(comeco.vf[28 + c], _mm_shuffle_ps(canto, z, _MM_SHUFFLE(2, 0, 1, 0)));
        }
        const __m128 centro = _mm_loadu_ps(D + 4u * 1016u), soma = _mm_add_ps(hFin(centro), qw(D, 1017));
        const __m128 zw = _mm_unpackhi_ps(centro, _mm_setzero_ps()); // z 0
        _mm_storeu_ps(comeco.vf[2], _mm_shuffle_ps(soma, zw, _MM_SHUFFLE(1, 0, 1, 0)));
        comeco.vi[13] = 552; comeco.vi[14] = 764; comeco.vi[15] = 0x198 / 8;
        comeco.pc = 0x3968u;
        return true;
    }
    void comeca(VU1State &s, float *D) const
    {
        std::memcpy(s.vf[2], comeco.vf[2], 16); std::memcpy(s.vf[28], comeco.vf[28], 64);
        std::memcpy(&s.vi[13], &comeco.vi[13], 12);
        s.pc = comeco.pc;
        hIs(D, 1023, 1, naTela(s, D, true) ? 0x22Au : hW(D, 1023, 0) & 4u ? kLista : 0x3FFu);
    }
    // The second material: by the options in a first run, by the address that it left in q1023.y afterwards.
    static bool naTela(const VU1State &s, const float *D, bool inicio) { return inicio ? (hW(D, 1023, 0) & 7u) == 1u : (hW(D, 1023, 1) & 0xFFFFu) == 0x22Au; }
    static bool naTela(const VU1State &s, const float *D) { return naTela(s, D, s.pc == 0u); }
    static bool emLista(const VU1State &s, const float *D) { return s.pc == 0u ? (hW(D, 1023, 0) & 14u) == 14u : (hW(D, 1023, 1) & 0xFFFFu) == kLista; }
    static bool comLuz(const float *D) { return (hW(D, 980, 3) & 0xFFFFu) != 0u; }

    // Lots that this code covers; anything else goes to the translated program. Nothing is written before that.
    static bool cobre(const VU1State &s, const float *D, uint32_t top, uint32_t N, bool inicio, bool luz = false)
    {
        const auto vi = [&s](int r) { return uint32_t(s.vi[r]) & 0xFFFFu; };
        const auto negativo0 = [&s](int c) { const uint32_t b = bits(s.vf[c][3]); return b >> 31 && !(b & 0x7F800000u); }; // -0: z and w would differ
        const uint32_t a = vi(13), b = vi(14);
        return s.pc == 0x3968u && N >= 3u && N <= kMax && top + 4u * ((N + 3u) & ~3u) <= 552u && ((a == 552u && b == 764u) || (a == 764u && b == 552u)) && vi(15) == 0x198u / 8u &&
               (inicio || (hW(D, 1023, 1) & 0xFFFFu) == 0x3FFu || (hW(D, 1023, 1) & 0xFFFFu) == kLista || naTela(s, D, false)) && ((hW(D, 1023, 2) & 0xFFFFu) == 0u || (inicio ? (hW(D, 1023, 0) & 14u) == 14u : (hW(D, 1023, 1) & 0xFFFFu) == kLista)) && comLuz(D) == luz && (hW(D, 1020, 3) & 0x7FFFFFFFu) == 0u && hW(D, 1018, 1) >> 26 == 0xCu &&
               !negativo0(28) && !negativo0(29) && !negativo0(30);
    }
    static constexpr uint64_t kDepois = 3; // cycles after it
    // Up to the XGKICK with the second material: the colours go four at a time, the vertices two.
    static uint64_t ciclosTela(uint32_t N)
    {
        static constexpr uint8_t resto[4] = {122, 137, 132, 127};
        return (33u * N + resto[N & 3u]) / 2u;
    }
    // Cycles up to the XGKICK (or to the end, when discarded). They depend on N alone.
    static uint64_t ciclos(Lote l, uint32_t N)
    {
        static constexpr uint8_t desenho[4] = {70, 89, 75, 84}, descarte[4] = {54, 73, 59, 68};
        return l == Lote::Desenhado ? 23u * N + desenho[N & 3u] : 14u * N + descarte[N & 3u];
    }

    // ---- Lots that are cut ----
    struct Ponto { __m128 pos, pesos; }; // x, y and w (z is not used); in y, z and w how much of each vertex of the triangle
    static constexpr uint32_t kPontos = 32u; // six planes, and a pair of crossings for every two edges
    // The words of the scratch that are not kept, until a lot writes over them, because other lots may take them for a vertex:
    // [0] x of the weights, [1] z of what the near plane made when vf14.z was not right. A bit for each qword. Nothing but
    // PS2X_VU_HLE_VERIFY reads them, so without it they are not worked out.
    static inline const bool anotando = verificacao() != 0;
    static inline thread_local uint64_t manchas[2][16] = {};
    static bool solta(uint32_t q, uint32_t c) { return (c == 0u || c == 2u) && (manchas[c >> 1][q >> 6 & 15u] >> (q & 63u) & 1u) != 0u; }
    // The qwords from `q` on that were written, a bit for each, and which of them hold such an x or z.
    static void anota(uint32_t q, uint64_t escritos, uint64_t x, uint64_t z)
    {
        const uint32_t a = q >> 6 & 15u, d = q & 63u;
        manchas[0][a] = (manchas[0][a] & ~(escritos << d)) | x << d;
        manchas[1][a] = (manchas[1][a] & ~(escritos << d)) | z << d;
        if (d == 0u || escritos >> (64u - d) == 0u) return;
        const uint32_t b = (a + 1u) & 15u, e = 64u - d;
        manchas[0][b] = (manchas[0][b] & ~(escritos >> e)) | x >> e;
        manchas[1][b] = (manchas[1][b] & ~(escritos >> e)) | z >> e;
    }
    // What a plane wrote from `q` on: `m` vertices, those from `desde` on with a z that was left, and perhaps a start that did
    // not stay, with its weights or not.
    [[gnu::noinline, gnu::cold]] static void anotaPlano(uint32_t q, uint32_t m, uint32_t desde, bool saiu, bool comPesos)
    {
        const uint64_t aqui = uint64_t(1) << 2u * m, pares = 0x5555555555555555ull; // the positions
        const uint64_t escritos = (aqui - 1u) | (!saiu ? 0u : comPesos ? 3u * aqui : aqui);
        anota(q, escritos, escritos & ~pares, desde == kPontos ? 0u : (escritos & pares) >> 2u * desde << 2u * desde);
    }
    static void limpa(uint32_t q, uint32_t quantos)
    {
        if (!anotando)
            return;
        for (uint32_t fim = std::min(q + quantos, 1024u); q < fim;)
        {
            const uint32_t n = std::min(fim - q, 64u - (q & 63u));
            const uint64_t bits = ~((n == 64u ? ~uint64_t(0) : (uint64_t(1) << n) - 1u) << (q & 63u));
            manchas[0][q >> 6] &= bits; manchas[1][q >> 6] &= bits;
            q += n;
        }
    }
    static void grava(float *D, uint32_t q, __m128 v) { _mm_storeu_ps(D + 4u * (q & 1023u), v); } // the callers note it
    // The five qwords before the polygons of a strip: the weights of its triangles, all but x, and room for two positions.
    static void cantos(float *D, uint32_t r)
    {
        const auto pesos = [&](uint32_t q, __m128 v) { grava(D, q, _mm_blend_ps(v, _mm_loadu_ps(D + 4u * q), 1)); };
        pesos(r, _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f));
        grava(D, r + 2u, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f));
        pesos(r + 4u, _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f));
        if (anotando) anota(r, 31u, 17u, 0u);
    }
    // One plane, around the polygon from the edge p[0] -> p[1]. `dist`: how far inside. The first plane (-z) puts out the end of
    // each edge, the others the start; `custo`: cycles of an edge outside, inside, going out and coming in.
    // Also as the original does it in memory, from qword `q` on, two per vertex, because other programs send out what is left
    // there: but for -z, the start of an edge is written before it is known to stay (`pesosFora`: its weights too).
    // The z of the scratch, that nothing else uses: -z leaves in the vertices that it makes what the register had.
    struct Resto { float z; bool herdado, nele = false, passou = false; }; // the register; whether an earlier program left it, and not as the original does; whether what was left got to this polygon; whether nothing was left after the last plane
    template <bool inteiro, class Dist, class Marca> static uint64_t apara(float *D, uint32_t &q, Resto &resto, Ponto *p, uint32_t &n, bool fim, bool pesosFora, const uint8_t (&custo)[4], Dist &&dist, Marca &&marca)
    {
        Ponto o[kPontos];
        uint32_t m = 0, saiu = ~0u, desde = resto.nele ? 0u : kPontos; // where a start that did not stay was; the first vertex with a z that was left
        uint64_t cy = 0;
        const auto poe = [&](const Ponto &v) { grava(D, q + 2u * m, v.pos); grava(D, q + 2u * m + 1u, v.pesos); o[m++] = v; };
        for (uint32_t i = 0; i < n; ++i) p[i].pos = _mm_add_ps(hFin(p[i].pos), _mm_setzero_ps()); // no -0: its inverse has a sign (z may be anything)
        for (uint32_t i = 0; i < n; ++i)
        {
            const Ponto &a = p[i], &b = p[i + 1u == n ? 0u : i + 1u];
            float ga, gb; // before the last sum, which the divisor does not see
            const __m128 da = dist(a.pos, ga), db = dist(b.pos, gb);
            const bool fa = _mm_movemask_ps(da) & 1, fb = _mm_movemask_ps(db) & 1;
            cy += custo[fa ? fb ? 0 : 3 : fb ? 2 : 1];
            if (!fim && !fa) poe(a);
            else if (!fim && fb)
            {
                grava(D, q + 2u * m, a.pos);
                if (pesosFora) grava(D, q + 2u * m + 1u, a.pesos);
                saiu = m;
            }
            const __m128 d0 = todos(da, 0), d1 = todos(db, 0);
            const auto cruz = [&](__m128 x0, __m128 x1) { return _mm_sub_ps(_mm_mul_ps(x0, d1), _mm_mul_ps(x1, d0)); };
            __m128 novo = cruz(a.pos, b.pos);
            if (fa != fb)
            {
                uint32_t st = 0;
                const __m128 inverso = hDiv(1.0f, _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(gb), _mm_set_ss(ga))), st);
                novo = _mm_mul_ps(novo, inverso);
                if (fim && !inteiro)
                {
                    novo = _mm_blend_ps(novo, _mm_set1_ps(resto.z), 4);
                    if (resto.herdado && !resto.nele) { resto.nele = true; desde = m; }
                }
                poe({novo, _mm_mul_ps(cruz(a.pesos, b.pesos), inverso)});
                marca(o[m - 1u].pos, true);
            }
            if (fim && !fb) { poe(b); marca(b.pos, false); }
            if (!fim || (inteiro && !(fa && fb))) { resto.z = hS(novo, 2); resto.herdado = resto.nele; }
        }
        if (anotando) anotaPlano(q, m, desde, saiu == m, pesosFora);
        n = m;
        q += 2u * m;
        for (uint32_t i = 0; i < m; ++i) p[i] = o[i];
        return cy;
    }
    // From the edge that closes the polygon: the next plane starts there.
    static void gira(Ponto *p, uint32_t n) { const Ponto u = p[n - 1u]; for (uint32_t i = n - 1u; i > 0u; --i) p[i] = p[i - 1u]; p[0] = u; }

    // Where the planes +x -x +y -y +z -z leave a position.
    static uint32_t lado(__m128 p, __m128 k1, __m128 k0) { return hClip(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(p, p, _MM_SHUFFLE(3, 3, 1, 0)), k1), k0), p); }
    // The planes, on the triangle in `p`, whose clip flags are the last three of `marcas`: what is left of it, `m` vertices
    // (none: outside), and the cycles. `q`: where in memory the original puts what it cuts;
    // `fundo`: the z of the translation, which it leaves in the register of Resto.
    // `Tira`: triangles of a strip. The loose ones find out later that nothing is left; and in F2 and in C1 (`TiraC`) the vertex
    // inside only comes with the near plane.
    enum Forma { Tira, SoltosL, SoltosF, TiraC };
    template <bool inteiro = false, Forma forma = Tira> static uint64_t planos(float *D, uint32_t &q, Resto &resto, float fundo, Ponto *p, uint32_t &m, uint32_t &marcas)
    {
        m = 0;
        resto.nele = resto.passou = false;
        if ((marcas & marcas >> 6 & marcas >> 12 & 32u) != 0u)
            return 2u;
        const __m128 zero = _mm_setzero_ps(), c21 = qw(D, 1021), c22 = qw(D, 1022), k1 = _mm_setr_ps(hS(c21, 1), hS(c22, 1), hS(c22, 2), 1.0f), k0 = _mm_setr_ps(0.0f, 0.0f, hS(c21, 2), 0.0f);
        uint64_t cy = 4u;
        m = 3;
        const bool perto = ((marcas | marcas >> 6 | marcas >> 12) & 32u) != 0u;
        const uint32_t antes = marcas & marcas >> 6 & marcas >> 12 & marcas >> 18;
        if ((forma != SoltosF && forma != TiraC) || perto) marcas <<= 6; // a vertex inside, which the test of the far plane is too early to see
        bool girado = true; // p[0] is where the next plane starts, and not the first one to put out
        if (perto)
        {
            static constexpr uint8_t custo[4] = {11, 13, 22, 24};
            const __m128 limite = todos(c22, 3), menos = _mm_sub_ps(zero, limite);
            cy += 1u + apara<inteiro>(D, q, resto, p, m, true, false, custo, [&](__m128 v, float &g) { g = hS(v, 3); return _mm_sub_ps(_mm_add_ps(zero, todos(v, 3)), limite); },
                             [&](__m128 v, bool novo) { marcas = marcas << 6 | (novo ? hClip(_mm_blend_ps(_mm_mul_ps(v, k1), menos, 4), v) : lado(v, k1, k0)); }) + 2u;
            girado = false;
        }
        if (m == 0u)
            return cy;
        const uint32_t algum = marcas | marcas >> 6 | marcas >> 12 | marcas >> 18, todas = marcas & marcas >> 6 & marcas >> 12 & marcas >> 18;
        for (int k = 4; k >= 0; --k) // +z -y +y -x +x
        {
            cy += k == 4 ? 3u : 2u;
            if ((algum & ((2u << k) - 1u)) == 0u) break;
            cy += 2u;
            if ((k == 4 && !perto ? antes : todas) >> k & 1u) { m = 0; return cy; }
            cy += 2u;
            if ((algum >> k & 1u) == 0u) { cy += k != 0 ? 1u : 0u; continue; }
            cy += 1u;
            if (!girado) gira(p, m);
            static constexpr uint8_t custoZ[4] = {9, 12, 19, 20}, custo[4] = {10, 12, 20, 21};
            const int c = k >> 1;
            const __m128 escalaP = todos(c == 0 ? c21 : c22, 1), longe = todos(c21, 3);
            cy += apara<inteiro>(D, q, resto, p, m, false, k != 4, k == 4 ? custoZ : custo, [&](__m128 v, float &g)
            {
                const __m128 W = todos(v, 3);
                __m128 d;
                if (k == 4) d = _mm_sub_ps(zero, W);
                else { const __m128 e = _mm_mul_ps(escalaP, todos(v, c)); d = k & 1 ? _mm_add_ps(W, e) : _mm_sub_ps(W, e); }
                g = hS(d, 0);
                return _mm_add_ps(d, k == 4 ? longe : zero);
            }, [](__m128, bool) {});
            girado = false;
            cy += k != 0 ? 3u : 0u;
            if (m == 0u && k != 0) return cy;
            if (k == 0 && m == 0u) { cy += forma == Tira || forma == TiraC ? 2u : 3u; resto.passou = true; }
        }
        if (!inteiro) { resto.z = fundo; resto.herdado = false; }
        return cy;
    }

    // The most cycles of a triangle, by the clip flags of its vertices together. One that crosses the near plane may cross others
    // there that no vertex is outside of.
    static uint32_t teto(uint32_t algum) { return tetoDoTriangulo(algum & 32u ? algum & 16u ? 6u : 5u : uint32_t(std::popcount(algum)), 60u, 55u, 14u, 24u); }
    // Whether the polygons of a triangle take no more than `folga` qwords. Only one that goes from the near plane to the far one
    // may take more, if it crosses the other four too: the original writes over what follows. Tried out on other memory.
    static bool cabe(const float *D, __m128 a, __m128 b, __m128 c, uint32_t marcas, uint32_t folga)
    {
        uint32_t q, m;
        ensaia(D, a, b, c, marcas, q, m);
        return q + 2u <= folga; // two more: a start that did not stay
    }
    static uint32_t ensaia(const float *D, __m128 a, __m128 b, __m128 c, uint32_t marcas, uint32_t &q, uint32_t &m)
    {
        static thread_local float ensaio[4096];
        static thread_local uint64_t antes[2][16];
        std::memcpy(ensaio + 4u * 1021u, D + 4u * 1021u, 32);
        if (anotando) std::memcpy(antes, manchas, sizeof antes);
        Ponto p[kPontos] = {{a, _mm_setzero_ps()}, {b, _mm_setzero_ps()}, {c, _mm_setzero_ps()}};
        Resto z{0.0f, false};
        q = 0u;
        const uint64_t cy = planos(ensaio, q, z, 0.0f, p, m, marcas);
        if (anotando) std::memcpy(manchas, antes, sizeof antes);
        return uint32_t(cy);
    }
    // teto() of the triangles of a strip, closer for those that the near plane looks at: behind it, or cut by it, and these are
    // tried out. `folga` or more: it may not fit.
    template <class Vertice> static uint32_t exato(const float *D, uint32_t N, uint32_t folga, const uint8_t *sai, Vertice &&vertice)
    {
        uint32_t t = 0;
        for (uint32_t i = 2; i < N && t <= folga; ++i)
        {
            const uint32_t algum = sai[i - 2u] | sai[i - 1u] | sai[i];
            if ((algum & 32u) == 0u) { t += teto(algum); continue; }
            t += teto(0u);
            if ((sai[i - 2u] & sai[i - 1u] & sai[i] & 32u) != 0u) continue;
            uint32_t q, m;
            t += ensaia(D, vertice(i - 2u), vertice(i - 1u), vertice(i), uint32_t(sai[i - 2u]) << 12 | uint32_t(sai[i - 1u]) << 6 | sai[i], q, m);
            t += 24u * m;
        }
        return t;
    }

    // A cut lot: where the scratch is in the buffer, how many vertices close a packet, and the room for the polygons of a triangle.
    struct Corte { uint32_t rascunho, cheio, folga; };
    static constexpr Corte kCorte = {140u, 46u, 67u};
    // Triangle by triangle, after deixa(): whole ones go on in the same strip, cut ones become a strip of their own.
    template <bool prontas = false, class Entrega> uint64_t corta(const Corte &medidas, VU1State &s, float *D, uint32_t top, uint32_t N, uint64_t cy, Entrega &&entrega)
    {
        const __m128 c21 = qw(D, 1021), c22 = qw(D, 1022), nevoa = qw(D, 1014), escala = qw(D, 1019), zero = _mm_setzero_ps(), um = _mm_set1_ps(1.0f);
        const __m128 centro = _mm_add_ps(hFin(_mm_loadu_ps(s.vf[2])), zero), minimo = todos(hNorm(_mm_loadu_ps(s.vf[2])), 3), fundo = _mm_add_ps(zero, todos(hFin(_mm_loadu_ps(s.vf[31])), 2));
        const __m128 fk = todos(nevoa, 2), f0 = _mm_mul_ps(todos(nevoa, 3), fk), maximo = _mm_set1_ps(255.0f), k1 = _mm_setr_ps(hS(c21, 1), hS(c22, 1), hS(c22, 2), 1.0f), k0 = _mm_setr_ps(0.0f, 0.0f, hS(c21, 2), 0.0f);
        const float *const malha = D + 4u * top;
        const auto vertice = [&](uint32_t i) { return _mm_setr_ps(x[i], y[i], w[i], w[i]); };
        const auto textura = [&](uint32_t i) { return _mm_blend_ps(_mm_loadu_ps(malha + 16u * i + 4u), _mm_castsi128_ps(_mm_set1_epi32(corte[i] != 0.0f ? 0x8000 : 0)), 8); }; // and the no-draw word, which goes out with it
        const auto cor = [&](uint32_t i) { return corDa<prontas>(malha + 16u * i + 8u, escala); };
        uint32_t saida = uint32_t(s.vi[14]) & 0xFFFFu, outra = uint32_t(s.vi[13]) & 0xFFFFu, n = 0;
        // `corte`: 0x8000 for a vertex that closes nothing; `meia`: the last word goes through a 16-bit register.
        const auto poe = [&](__m128 pos, __m128 st, __m128 c, uint32_t corte_, bool meia)
        {
            float *const q = D + 4u * (saida + 1u + 3u * n++);
            const __m128 W = todos(pos, 3), Q = hFin(_mm_div_ps(um, W));
            const __m128 F = _mm_max_ps(_mm_min_ps(_mm_sub_ps(_mm_mul_ps(W, fk), f0), maximo), minimo);
            __m128i onde = _mm_castps_si128(hFtoi(_mm_blend_ps(_mm_add_ps(centro, _mm_mul_ps(_mm_blend_ps(pos, fundo, 4), Q)), F, 8), 16.0f));
            if (meia) onde = _mm_or_si128(_mm_and_si128(onde, _mm_setr_epi32(-1, -1, -1, 0xFFFF)), _mm_setr_epi32(0, 0, 0, int(corte_)));
            _mm_storeu_ps(q, _mm_blend_ps(_mm_mul_ps(_mm_blend_ps(hFin(st), um, 4), Q), st, 8));
            _mm_storeu_ps(q + 4, hFtoi(c, 1.0f));
            _mm_storeu_si128(reinterpret_cast<__m128i *>(q + 8), onde);
        };
        float resto10 = s.vf[10][3]; // vf10.w: the fog of the first vertex, or the alpha of the second
        const __m128 base = _mm_mul_ps(todos(nevoa, 3), _mm_sub_ps(zero, fk));
        const auto nevoaDe = [&](uint32_t i) { return _mm_add_ss(base, _mm_mul_ss(_mm_load_ss(w + i), fk)); };
        Resto z14{s.vf[14][2], !catorze};
        const float *quinze = nullptr;
        uint32_t t = 2, marcas = sai[(N - 1u) | 1u]; // the last vertex that was tested
        const auto tres = [&]() { marcas = marcas << 18 | uint32_t(sai[t - 2u]) << 12 | uint32_t(sai[t - 1u]) << 6 | sai[t]; };
        for (bool acabou = false; !acabou;)
        {
            n = 0;
            cy += 15u;
            // The scratch of the original, over what an older packet left there: the weights of the three vertices, and
            // below, for each triangle, the third and the first. Then come the polygons, in planos(). Other programs send out
            // what is left there. Not reproduced: x of the weights, and z where Resto::nele says so: see manchas.
            const uint32_t r = saida + medidas.rascunho;
            cantos(D, r);
            __m128 v0 = vertice(t - 2u), v1 = vertice(t - 1u), v2 = vertice(t); // z: only for the scratch
            bool emTira = false, cheio = false;
            tres();
            do // the triangle t-2, t-1, t
            {
                Ponto p[kPontos];
                uint32_t m = 0;
                cy += 3u;
                grava(D, r + 1u, v2); grava(D, r + 3u, v0);
                bool inteiro = false;
                if (corte[t] == 0.0f)
                {
                    _mm_store_ss(&resto10, nevoaDe(t - 2u));
                    cy += 3u;
                    inteiro = (marcas & 0x3FFFFu) == 0u;
                    if (!inteiro)
                    {
                        p[0] = {v0, _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f)}; p[1] = {v1, _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f)}; p[2] = {v2, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f)};
                        uint32_t onde = r + 5u;
                        cy += planos(D, onde, z14, hS(fundo, 2), p, m, marcas);
                    }
                }
                if (inteiro)
                {
                    cy += emTira ? 17u : 37u;
                    s.vf[7][3] = hS(textura(t - 1u), 3);
                    if (!emTira)
                    {
                        poe(v0, textura(t - 2u), cor(t - 2u), 0x8000u, true);
                        poe(v1, textura(t - 1u), cor(t - 1u), 0x8000u, true);
                        _mm_store_ss(&resto10, hFtoi(_mm_max_ss(_mm_min_ss(nevoaDe(t - 2u), maximo), minimo), 16.0f)); // already converted
                    }
                    poe(v2, textura(t), cor(t), 0u, false);
                    if (!emTira) v1 = _mm_blend_ps(v1, fundo, 4);
                    v2 = _mm_blend_ps(v2, fundo, 4);
                    emTira = true;
                }
                else
                {
                    emTira = false;
                    if (m == 0u) cy += 5u;
                    else
                    {
                        cy += 2u + 18u + 3u;
                        const __m128 t0 = hFin(textura(t - 2u)), t1 = hFin(textura(t - 1u)), t2 = hFin(textura(t)), h0 = cor(t - 2u), h1 = cor(t - 1u), h2 = cor(t);
                        resto10 = hS(h1, 3);
                        s.vf[7][3] = hS(textura(t - 1u), 3);
                        const auto mistura = [](const Ponto &g, __m128 a, __m128 b, __m128 c) { return _mm_add_ps(_mm_add_ps(_mm_mul_ps(a, todos(g.pesos, 1)), _mm_mul_ps(b, todos(g.pesos, 2))), _mm_mul_ps(c, todos(g.pesos, 3))); };
                        for (uint32_t k = 0; k < m; ++k) // first, last, second, last but one...
                        {
                            const Ponto &g = p[k & 1u ? m - 1u - (k >> 1) : k >> 1];
                            poe(g.pos, mistura(g, t0, t1, t2), mistura(g, h0, h1, h2), k < 2u ? 0x8000u : 0u, true);
                            cy += k & 1u ? 15u : 11u;
                            if ((k & 1u) && k + 1u < m) cy += 4u;
                        }
                    }
                }
                ++t;
                v0 = _mm_add_ps(v1, zero); v1 = _mm_add_ps(v2, zero); v2 = _mm_add_ps(vertice(t), zero);
                cy += 2u;
                cheio = n >= medidas.cheio;
                acabou = t == N;
                const __m128 seguinte = hFin(_mm_loadu_ps(malha + 16u * t)); // after the last one, whatever is there
                marcas = marcas << 6 | sai[t - 2u];
                quinze = malha + 16u * t + 3u;
                if (!cheio)
                {
                    quinze += 16;
                    marcas = marcas << 12 | uint32_t(sai[t - 1u]) << 6 | lado(seguinte, k1, k0);
                    cy += 2u;
                }
            } while (!cheio && !acabou);
            cy += 5u;
            if (n < 3u)
                break;
            const uint32_t etiqueta_ = 0x8000u | n;
            std::memcpy(D + 4u * saida, &etiqueta_, 4);
            cy = entrega(cy + 4u, saida) + 4u + (acabou ? 2u : 0u);
            std::swap(saida, outra);
        }
        s.vi[14] = int32_t(saida); s.vi[13] = int32_t(outra);
        s.vf[10][3] = resto10;
        std::memcpy(&s.vf[15][3], quinze, 4); // w of the vertex that it had read ahead
        if (!z14.herdado) poeCatorze(s, &z14.z);
        s.clip = marcas & 0xFFFFFFu;
        return cy + 2u;
    }

    // ---- Loose triangles ----
    // Whether the polygons of each one fit in the scratch. Their cycles always fit: at most kMax / 3 triangles of teto(63).
    template <class Vertice> static bool cabem(const float *D, uint32_t N, const uint8_t *sai, Vertice &&vertice)
    {
        for (uint32_t i = 0; i < N; i += 3u)
            if (((sai[i] | sai[i + 1u] | sai[i + 2u]) & 48u) == 48u && !cabe(D, vertice(i), vertice(i + 1u), vertice(i + 2u), uint32_t(sai[i]) << 12 | uint32_t(sai[i + 1u]) << 6 | sai[i + 2u], kCorte.folga))
                return false;
        return true;
    }
    // A cut lot of loose triangles, after the positions and the colours were left over the mesh: whole ones go out as they are, cut
    // ones as a fan, each triangle on its own. `sai`: the clip flags of the vertices. `faces`: the third no-draw word of a
    // triangle leaves it out (L); otherwise a packet starts with a clip test of nothing, and one that is full leaves the third
    // vertex of the next triangle untested (F2). The next triangle is always read ahead, and after the last one that is whatever
    // is there, the packet too.
    template <bool faces, class Entrega> static uint64_t cortaLista(VU1State &s, float *D, uint32_t top, uint32_t N, uint64_t cy, uint32_t marcas, const uint8_t *sai, Entrega &&entrega)
    {
        const __m128 c21 = qw(D, 1021), c22 = qw(D, 1022), nevoa = qw(D, 1014), zero = _mm_setzero_ps(), um = _mm_set1_ps(1.0f), fk = todos(nevoa, 2), f0 = _mm_mul_ps(todos(nevoa, 3), fk), maximo = _mm_set1_ps(255.0f);
        const __m128 centro = _mm_add_ps(hFin(_mm_loadu_ps(s.vf[2])), zero), minimo = todos(centro, 3), fundo = todos(_mm_add_ps(hFin(_mm_loadu_ps(s.vf[31])), zero), 2);
        const __m128 k1 = _mm_setr_ps(hS(c21, 1), hS(c22, 1), hS(c22, 2), 1.0f), k0 = _mm_setr_ps(0.0f, 0.0f, hS(c21, 2), 0.0f);
        const auto qword = [&](uint32_t i, uint32_t q) { return _mm_loadu_ps(D + 4u * (top + 4u * i + q)); };
        const auto longe = [&](__m128 w_) { return _mm_add_ps(_mm_add_ps(zero, todos(k0, 2)), _mm_mul_ps(todos(k1, 2), w_)); }; // z for the test
        uint32_t livre = uint32_t(s.vi[14]) & 0xFFFFu, outro = uint32_t(s.vi[13]) & 0xFFFFu, n = 0, t = 0;
        struct Pronto { __m128 st, cor, onde; };
        const auto projeta = [&](__m128 p, __m128 st, __m128 cor, __m128 quarta)
        {
            const __m128 W = todos(p, 3), Q = hFin(_mm_div_ps(um, W)), F = _mm_max_ps(_mm_min_ps(_mm_sub_ps(_mm_mul_ps(W, fk), f0), maximo), minimo);
            return Pronto{_mm_blend_ps(_mm_mul_ps(st, Q), quarta, 8), hFtoi(cor, 1.0f), hFtoi(_mm_blend_ps(_mm_add_ps(centro, _mm_mul_ps(_mm_blend_ps(p, fundo, 4), Q)), F, 8), 16.0f)};
        };
        const auto poe = [&](const Pronto &v) { float *const q = D + 4u * (livre + 1u + 3u * n++); _mm_storeu_ps(q, v.st); _mm_storeu_ps(q + 4, v.cor); _mm_storeu_ps(q + 8, v.onde); limpa(uint32_t(q - D) / 4u, 3u); };
        __m128 seguinte[3] = {zero, zero, zero};
        const auto adianta = [&]() { for (uint32_t k = 0; k < 3u && t + 3u >= N; ++k) seguinte[k] = hFin(qword(t + 3u + k, 0)); };
        const auto marca = [&](uint32_t k) { return t + 3u < N ? uint32_t(sai[t + 3u + k]) : lado(seguinte[k], k1, k0); };
        for (bool acabou = false; !acabou;)
        {
            n = 0;
            cy += 16u;
            marcas = (faces ? marcas << 18 : 0u) | uint32_t(sai[t]) << 12 | uint32_t(sai[t + 1u]) << 6 | sai[t + 2u];
            const uint32_t r = livre + kCorte.rascunho; // the scratch, as in corta()
            cantos(D, r);
            adianta();
            bool cheio = false, primeiroDele = true; // the first of the packet is not read through a sum
            do
            {
                const __m128 v0 = qword(t, 0), v1 = primeiroDele ? qword(t + 1u, 0) : _mm_add_ps(hFin(qword(t + 1u, 0)), zero), v2 = primeiroDele ? qword(t + 2u, 0) : _mm_add_ps(hFin(qword(t + 2u, 0)), zero);
                primeiroDele = false;
                grava(D, r + 1u, v2); grava(D, r + 3u, v0);
                if (faces && (hW(D, top + 4u * t + 9u, 3) & 0xFFFFu) != 0u)
                    cy += 3u + 4u;
                else if (cy += faces ? 6u : 5u; (marcas & 0x3FFFFu) == 0u)
                {
                    cy += 30u;
                    const auto inteiro = [&](uint32_t i, __m128 v) { const __m128 st = qword(i, 1); return projeta(hFin(v), _mm_blend_ps(hFin(st), um, 4), hFin(qword(i, 2)), st); };
                    const Pronto a = inteiro(t, v0), b = inteiro(t + 1u, v1), c = inteiro(t + 2u, v2);
                    poe(a); poe(b); poe(c);
                    s.vf[7][3] = hS(qword(t, 1), 3);
                    _mm_store_ss(&s.vf[15][3], todos(a.onde, 3)); // the fog, already converted
                }
                else
                {
                    Ponto p[kPontos];
                    uint32_t m = 0, rascunho = r + 5u;
                    p[0] = {v0, _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f)}; p[1] = {v1, _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f)}; p[2] = {v2, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f)};
                    Resto z14{hS(longe(todos(hFin(v2), 3)), 0), false}; // the test of the third vertex left it
                    cy += planos<false, faces ? SoltosL : SoltosF>(D, rascunho, z14, hS(fundo, 2), p, m, marcas);
                    if (z14.passou) std::memcpy(&s.vf[15][3], D + 4u * rascunho + 3u, 4); // read before it finds out
                    if (m == 0u) cy += 4u;
                    else
                    {
                        cy += 45u + 15u * (m - 2u);
                        const __m128 t0 = _mm_blend_ps(hFin(qword(t, 1)), um, 4), t1 = _mm_blend_ps(hFin(qword(t + 1u, 1)), um, 4), t2 = _mm_blend_ps(hFin(qword(t + 2u, 1)), um, 4), h0 = hFin(qword(t, 2)), h1 = hFin(qword(t + 1u, 2)), h2 = hFin(qword(t + 2u, 2));
                        // From the memory, where the packet may already have gone over it: in the order of the original.
                        const float *q = D + 4u * (rascunho - 2u * m);
                        const auto mistura = [](__m128 w_, __m128 a, __m128 b, __m128 c) { return _mm_add_ps(_mm_add_ps(_mm_mul_ps(a, todos(w_, 1)), _mm_mul_ps(b, todos(w_, 2))), _mm_mul_ps(c, todos(w_, 3))); };
                        __m128 quarta = zero; // the fan takes the fourth word of its texture coordinates once, from its second vertex
                        const auto faz = [&](__m128 pos, __m128 pesos, bool nova) { pesos = hFin(pesos); const __m128 st = mistura(pesos, t0, t1, t2); if (nova) quarta = st; return projeta(hFin(pos), st, mistura(pesos, h0, h1, h2), quarta); };
                        const Pronto primeiro = faz(_mm_loadu_ps(q), _mm_loadu_ps(q + 4), true);
                        Pronto antes = faz(_mm_loadu_ps(q + 8), _mm_loadu_ps(q + 12), true), agora = faz(_mm_loadu_ps(q + 16), _mm_loadu_ps(q + 20), false);
                        for (uint32_t k = 3u; k <= m; ++k)
                        {
                            poe(primeiro);
                            const __m128 pos = _mm_loadu_ps(q + 8u * k);
                            poe(antes);
                            const __m128 pesos = _mm_loadu_ps(q + 8u * k + 4u);
                            poe(agora);
                            antes = agora;
                            if (k < m) agora = faz(pos, pesos, false);
                        }
                        s.vf[7][3] = hS(qword(t + 1u, 1), 3); s.vf[10][3] = hS(qword(t + 1u, 2), 3);
                        _mm_store_ss(&s.vf[15][3], todos(primeiro.onde, 3));
                    }
                }
                cheio = n >= kCorte.cheio;
                const uint32_t dois = marca(0) << 6 | marca(1);
                marcas = faces || !cheio ? marcas << 18 | dois << 6 | marca(2) : marcas << 12 | dois;
                const float z = hS(longe(t + 3u < N ? todos(hFin(qword(t + 5u, 0)), 3) : todos(seguinte[2], 3)), 0);
                poeCatorze(s, &z);
                t += 3u;
                acabou = t == N;
                if (!acabou) adianta();
                cy += cheio ? faces ? 4u : 3u : !faces ? 5u : acabou ? 6u : 8u;
            } while (!cheio && !acabou);
            cy += 5u;
            if (n < 3u)
                break;
            const uint32_t etiqueta_ = 0x8000u | n;
            std::memcpy(D + 4u * livre, &etiqueta_, 4);
            cy = entrega(cy + 4u, livre) + 3u + (acabou ? 2u : 0u);
            std::swap(livre, outro);
        }
        s.vi[13] = int32_t(outro); s.vi[14] = int32_t(livre);
        s.clip = marcas & 0xFFFFFFu;
        return cy + 2u;
    }

    // The exit 0x59e (1023.x = 14 or 15): the same mesh as loose triangles.
    static constexpr uint32_t kLista = 0x2cf0u / 8u;
    Lote transformaLista(const VU1State &s, const float *D, uint32_t top, uint32_t N)
    {
        return transforma(s, D, N, [p = D + 4u * top, N](uint32_t i, __m128 &a, __m128 &b, __m128 &c)
        {
            const auto v = [&](uint32_t k) { return _mm_loadu_ps(p + 16u * std::min(i + k, N - 1u)); };
            a = v(0); b = v(1); c = v(2);
            __m128 d = v(3);
            _MM_TRANSPOSE4_PS(a, b, c, d);
        });
    }
    // As faces(), with a cross product for each triangle, and what is left over the mesh, as deixa(). q1023.z = 0x20 turns the side
    // around: the sign, 0x20 too, is added to it, and the carry decides.
    void facesLista(float *D, uint32_t top, uint32_t N)
    {
        const uint32_t vira = ((hW(D, 1023, 2) & 0xFFFFu) + 0x7FE0u) | 0x7FE0u;
        for (uint32_t i = 0; i < N; i += 3u)
        {
            const float nx = y[i + 1u] * w[i] - y[i] * w[i + 1u], ny = w[i + 1u] * x[i] - w[i] * x[i + 1u], nz = x[i + 1u] * y[i] - x[i] * y[i + 1u];
            const float soma = nz * w[i + 2u] + nx * x[i + 2u] + ny * y[i + 2u];
            corte[i] = corte[i + 1u] = 0.0f;
            corte[i + 2u] = ((vira + (std::signbit(soma) ? 0x20u : 0u)) & 0x8000u) != 0u ? 2048.0f : 0.0f;
        }
        float *p = D + 4u * top;
        for (uint32_t i = 0; i < N; ++i, p += 16)
        {
            const uint32_t c = corte[i] != 0.0f ? 0x8000u : 0u;
            _mm_storeu_ps(p, _mm_setr_ps(x[i], y[i], w[i], w[i]));
            std::memcpy(p + 7, &c, 4);
        }
    }
    static uint64_t ciclosLista(Lote l, uint32_t N)
    {
        return (l == Lote::Desenhado ? 18u * N + 75u : 9u * N + 59u) + 10u * ((N + 3u) / 4u);
    }
    template <class Entrega> uint64_t aceitoLista(Lote l, VU1State &s, float *D, uint32_t top, uint32_t N, uint64_t cy, Entrega &&entrega)
    {
        const uint32_t livre = uint32_t(s.vi[14]) & 0xFFFFu, outro = uint32_t(s.vi[13]) & 0xFFFFu;
        const __m128 c21 = qw(D, 1021), c22 = qw(D, 1022), k1 = _mm_setr_ps(hS(c21, 1), hS(c22, 1), hS(c22, 2), 1.0f), k0 = _mm_setr_ps(0.0f, 0.0f, hS(c21, 2), 0.0f);
        for (uint32_t i = N > 4u ? N - 4u : 0u; i < N; ++i) s.clip = (s.clip << 6 | lado(_mm_setr_ps(x[i], y[i], w[i], w[i]), k1, k0)) & 0xFFFFFFu;
        etiqueta(D, outro); etiqueta(D, livre);
        facesLista(D, top, N);
        deixaCores(D, top, N);
        s.vf[15][3] = w[N - 3u];
        if (l == Lote::Descartado)
            return cy + ciclosLista(l, N);
        if (l == Lote::Cortado)
            return cortaLista<true>(s, D, top, N, cy + ciclosLista(l, N) - 1u, s.clip, sai, entrega);
        alignas(16) float depois[36]; // as in aceito()
        float *const fim = D + 4u * (livre + 1u + 3u * N);
        std::memcpy(depois, fim, sizeof depois);
        escreve<true>(s, D, top, N, livre);
        std::memcpy(fim, depois, sizeof depois);
        std::memcpy(&s.vf[7][3], D + 4u * (top + 4u * (N + (N & 1u)) + 1u) + 3u, 4);
        const uint32_t n = 0x8000u | N;
        std::memcpy(D + 4u * livre, &n, 4);
        limpa(livre, 3u * N + 1u);
        resto(s, D, top, N, true);
        const float z = hS(hFtoi(qw(D, top + 4u * ((N & ~1u) - 1u) + 2u), 1.0f), 2); // as in desenha()
        poeCatorze(s, &z);
        std::swap(s.vi[13], s.vi[14]);
        return entrega(cy + ciclosLista(l, N), livre) + kDepois;
    }

    // ---- What is kept, for PS2X_VU_HLE_VERIFY ----
    // The registers: word `c` of vf[r].
    static bool ficaVf(int r, int c) { return r == 0 || r == 2 || r == 31 || (r >= 28 && c != 2) || (r == 10 && c == 3) || (r == 7 && c == 3) || (r == 15 && c == 3 && quinzeSua); }
    // vf14.z: the near plane leaves it in the scratch, from where it gets to other lots. The translated programs do not keep it,
    // and then it is not promised until a lot writes it.
    static inline thread_local bool catorze = true;
    static void poeCatorze(VU1State &s, const float *z) { std::memcpy(&s.vf[14][2], z, 4); catorze = true; }
    static inline thread_local bool quinzeSua = false; // the last lot wrote vf15.w: the second material leaves the one that came
    static constexpr bool ficaVi(int r) { return r == 0 || r >= 13; }
    // Word `c` of qword `q`, after a lot (`s`: the state it left). `doLote`: one that the lot itself wrote or read, and
    // not just one it has to leave alone; false with doLote: written, but not as the original does.
    static bool fica(const VU1State &s, uint32_t top, uint32_t N, Lote l, uint32_t q, uint32_t c, bool &doLote)
    {
        doLote = true;
        if (q == 434u && c == 3u && q >= top + 4u * N) // scaled with the colours; see MalhaT
            return false;
        if (const uint32_t k = (q - top) & 3u; q >= top && q < top + 4u * ((N + 3u) & ~3u) && (k == 2u || (q < top + 4u * (N + (N & 1u)) && (k == 0u || (k == 1u && c == 3u)))))
            return true;
        const uint32_t enviado = uint32_t(s.vi[13]) & 0xFFFFu;
        for (const uint32_t b : {552u, 764u}) // tag, up to 68 vertices, scratch
            if (const uint32_t o = q - b; q >= b && o < 212u)
            {
                if (l == Lote::Cortado && solta(q, c))
                    return false;
                const bool pacote = l == Lote::Desenhado && b == enviado && o <= 3u * N;
                doLote = pacote || o == 0u;
                return true;
            }
        doLote = q == 1023u && c == 1u;
        return true;
    }

    // The second material: the packet at qword `saida`.
    static void tela(VU1State &s, float *D, uint32_t top, uint32_t N, uint32_t saida)
    {
        const __m128 nevoa = qw(D, 1014), k = todos(nevoa, 2), menosCentro = _mm_sub_ps(_mm_setzero_ps(), qw3(s.vf[2])), escala = qw(D, 1019), um = _mm_set1_ps(1.0f);
        const __m128 f0 = _mm_mul_ps(todos(nevoa, 3), k), f1 = _mm_add_ps(_mm_set1_ps(255.0f), f0), corte = _mm_sub_ps(f0, _mm_set1_ps(2048.5f));
        __m128 col[4]; // by columns, with w times the fog slope
        for (int c = 0; c < 4; ++c)
        {
            const __m128 m = qw3(s.vf[28 + c]);
            col[c] = _mm_blend_ps(_mm_add_ps(m, _mm_setzero_ps()), _mm_mul_ps(m, k), 8);
        }
        const auto linha = [&](int c, __m128 x, __m128 y, __m128 z) { return _mm_add_ps(_mm_add_ps(_mm_add_ps(todos(col[3], c), _mm_mul_ps(todos(col[0], c), x)), _mm_mul_ps(todos(col[1], c), y)), _mm_mul_ps(todos(col[2], c), z)); };
        const __m128 cx = todos(menosCentro, 0), cy = todos(menosCentro, 1), cz = todos(menosCentro, 2);
        __m128 ux = _mm_setzero_ps(), uy = ux, idx = ux, idy = ux, vdx = ux, vdy = ux; // the last vertex and its edge, both ways
        const auto antes = [](__m128 agora, __m128 ultimo) { return _mm_castsi128_ps(_mm_alignr_epi8(_mm_castps_si128(agora), _mm_castps_si128(ultimo), 12)); };
        const __m128 quarta[2] = {_mm_set1_ps(s.vf[7][3]), _mm_set1_ps(D[4u * 977u + 3u])}; // the fourth word of the texture coordinates: even vertices, odd ones
        const float *v = D + 4u * top;
        float *p = D + 4u * (saida + 1u);
        for (uint32_t i = 0; i < N; i += 4, v += 64, p += 48)
        {
            __m128 x = _mm_loadu_ps(v), y = _mm_loadu_ps(v + 16), z = _mm_loadu_ps(v + 32), t = _mm_loadu_ps(v + 48);
            _MM_TRANSPOSE4_PS(x, y, z, t);
            x = hFin(x); y = hFin(y); z = hFin(z);
            const __m128 W = linha(3, x, y, z), Q = hFin(_mm_div_ps(k, W));
            const __m128 X = _mm_mul_ps(linha(0, x, y, z), Q), Y = _mm_mul_ps(linha(1, x, y, z), Q), Z = _mm_mul_ps(_mm_add_ps(todos(col[3], 2), _mm_mul_ps(todos(col[2], 2), z)), Q);
            // The two edges of the triangle that each vertex closes, in the direction of the original: it matters for a zero.
            const __m128 ax = antes(X, ux), ay = antes(Y, uy), ix = _mm_sub_ps(X, ax), iy = _mm_sub_ps(Y, ay), vx = _mm_sub_ps(ax, X), vy = _mm_sub_ps(ay, Y);
            const __m128 ex = _mm_blend_ps(antes(ix, idx), ix, 10), ey = _mm_blend_ps(antes(iy, idy), iy, 10), gx = _mm_blend_ps(vx, antes(vx, vdx), 10), gy = _mm_blend_ps(vy, antes(vy, vdy), 10);
            __m128 virado = _mm_sub_ps(_mm_mul_ps(ex, gy), _mm_mul_ps(gx, ey));
            if (i == 0u) virado = _mm_blend_ps(virado, _mm_setzero_ps(), 3); // nothing is closed yet
            ux = X; uy = Y; idx = ix; idy = iy; vdx = vx; vdy = vy;
            __m128 a = hFtoi(_mm_sub_ps(X, cx), 16.0f), b = hFtoi(_mm_sub_ps(Y, cy), 16.0f), c = hFtoi(_mm_sub_ps(Z, cz), 16.0f);
            __m128 d = hFtoi(_mm_sub_ps(_mm_min_ps(_mm_max_ps(W, f0), f1), _mm_blendv_ps(f0, corte, virado)), 16.0f);
            _MM_TRANSPOSE4_PS(a, b, c, d);
            const __m128 st01 = _mm_unpacklo_ps(_mm_loadu_ps(v + 4), _mm_loadu_ps(v + 20)), st23 = _mm_unpacklo_ps(_mm_loadu_ps(v + 36), _mm_loadu_ps(v + 52));
            __m128 e = _mm_mul_ps(hFin(_mm_movelh_ps(st01, st23)), Q), f = _mm_mul_ps(hFin(_mm_movehl_ps(st23, st01)), Q), g = _mm_mul_ps(um, Q), h = _mm_setzero_ps();
            _MM_TRANSPOSE4_PS(e, f, g, h);
            const __m128 st[4] = {e, f, g, h}, onde[4] = {a, b, c, d};
            for (uint32_t j = 0; j < 4u && i + j < N; ++j)
            {
                float *const q = p + 12u * j;
                _mm_storeu_ps(q, _mm_blend_ps(st[j], quarta[j & 1u], 8));
                _mm_storeu_ps(q + 4, hFtoi(_mm_mul_ps(_mm_cvtepi32_ps(_mm_loadu_si128(reinterpret_cast<const __m128i *>(v + 16u * j + 8u))), escala), 1.0f));
                _mm_storeu_ps(q + 8, onde[j]);
            }
        }
        etiqueta(D, saida);
        const uint32_t n = 0x8000u | N;
        std::memcpy(D + 4u * saida, &n, 4);
        const __m128 fim = qw(D, top + 4u * (N | 1u)), W = linha(3, todos(fim, 0), todos(fim, 1), todos(fim, 2)); // it may be the tag
        _mm_store_ss(&s.vf[10][3], _mm_max_ss(W, f0));
    }
    static __m128 qw3(const float *v) { return hFin(_mm_loadu_ps(v)); }

    // `entrega(cycles, q)`, `maximo`, `total` and what comes back: as in MalhaP.
    template <class Entrega> Lote desenha(VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint32_t maximo, uint64_t &total, Entrega &&entrega)
    {
        total = 0;
        float *const D = reinterpret_cast<float *>(mem);
        const bool inicio = s.pc == 0u;
        if (inicio && !prepara(s, D))
            return Lote::Fora;
        const VU1State &e = inicio ? comeco : s;
        if (!cobre(e, D, top, N, inicio))
            return Lote::Fora;
        uint64_t cy = inicio ? kPreparo : 0u;
        if (naTela(s, D))
        {
            if (hS(todos(qw(D, 1014), 2), 0) == 0.0f || top + 4u * (N | 1u) > 1023u)
                return Lote::Fora;
            if (inicio)
                comeca(s, D);
            const uint32_t saida = uint32_t(s.vi[14]) & 0xFFFFu;
            quinzeSua = false;
            tela(s, D, top, N, saida);
            limpa(saida, 3u * N + 1u);
            deixaCores(D, top, N);
            poeCatorze(s, D + 4u * (top + 4u * (N + (N & 1u) - 1u) + 2u) + 2u);
            std::swap(s.vi[13], s.vi[14]);
            total = entrega(cy + (inicio ? 1u : 0u) + ciclosTela(N), saida) + kDepois;
            return Lote::Desenhado;
        }
        quinzeSua = true;
        if (emLista(s, D))
        {
            if (N % 3u != 0u) // the original would not stop
                return Lote::Fora;
            const Lote l = transformaLista(e, D, top, N);
            if (l == Lote::Cortado)
            {
                lados(D, N);
                if (!cabem(D, N, sai, [this](uint32_t i) { return _mm_setr_ps(x[i], y[i], w[i], w[i]); }))
                    return Lote::Fora;
            }
            if (inicio)
                comeca(s, D);
            total = aceitoLista(l, s, D, top, N, cy + (inicio ? 2u : 0u), entrega);
            return l;
        }
        const uint32_t M = N + (N & 1u); // the program walks in pairs: with an odd N, one more vertex decides
        const Lote l = transforma(e, D, top, M);
        if (const uint32_t resto = uint32_t(ciclos(l, N)) + 100u; l == Lote::Cortado && cruzam(D, N, maximo - resto) > maximo - resto)
            return l;
        if (inicio)
            comeca(s, D);
        total = aceito<false>(l, kCorte, s, D, top, N, cy, entrega);
        deixaCores(D, top, N);
        if (l == Lote::Desenhado) // the last colour converted by the second half of the loop
        {
            const float z = hS(hFtoi(qw(D, top + 4u * ((N & ~1u) - 1u) + 2u), 1.0f), 2);
            poeCatorze(s, &z);
        }
        return l;
    }
    // After transforma() and what may refuse the lot. `cy`: the cycles before this program or, of another one, of what differs
    // from it; returns the total. The colours over the mesh and, but for a cut lot, vf14.z are left to the caller.
    template <bool prontas, class Entrega> uint64_t aceito(Lote l, const Corte &medidas, VU1State &s, float *D, uint32_t top, uint32_t N, uint64_t cy, Entrega &&entrega)
    {
        const uint32_t M = N + (N & 1u);
        if (l == Lote::Cortado)
        {
            faces(M);
            etiqueta(D, uint32_t(s.vi[13]) & 0xFFFFu); etiqueta(D, uint32_t(s.vi[14]) & 0xFFFFu);
            deixa(D, top, M);
            return corta<prontas>(medidas, s, D, top, N, cy + ciclos(Lote::Descartado, N) - 1u, entrega);
        }
        if (l == Lote::Desenhado)
        {
            faces(M);
            const uint32_t saida = uint32_t(s.vi[14]) & 0xFFFFu, outra = uint32_t(s.vi[13]) & 0xFFFFu;
            alignas(16) float depois[36]; // it is written four vertices at a time; what follows the packet has to stay:
            float *const fim = D + 4u * (saida + 1u + 3u * N); // others send its fourth words out again
            std::memcpy(depois, fim, sizeof depois);
            escreve<prontas>(s, D, top, N, saida);
            std::memcpy(fim, depois, sizeof depois);
            etiqueta(D, saida); etiqueta(D, outra);
            std::memcpy(&s.vf[7][3], D + 4u * (top + 4u * M + 1u) + 3u, 4);
            const uint32_t n = 0x8000u | N; // end of packet, N vertices
            std::memcpy(D + 4u * saida, &n, 4);
            limpa(saida, 3u * N + 1u);
            deixa(D, top, M);
            resto(s, D, top, N, true);
            std::swap(s.vi[13], s.vi[14]);
            s.clip = 0u;
            return entrega(cy + ciclos(l, N), saida) + kDepois;
        }
        etiqueta(D, uint32_t(s.vi[13]) & 0xFFFFu); etiqueta(D, uint32_t(s.vi[14]) & 0xFFFFu);
        s.clip = recorte(D, M);
        faces(M);
        resto(s, D, top, N, false);
        deixa(D, top, M);
        return cy + ciclos(l, N);
    }
};

// Skinned and lit meshes of the characters (the programs that wait at 0x3a68 and 0x3c38), in plain C++. The two share
// the skinning, the lights and the projection; the first one sends the mesh out twice, the second time with the texture
// coordinates of a highlight that follows the normals. There is no clipping and no lot is thrown away.
// Two more programs with the highlight, that draw every triangle: 0x2b08, and 0x28a8, whose meshes have one matrix.
//
// INPUT
//   vf2, vf28..31  screen centre; matrix by columns
//   q696..         bones, 4 qwords each: columns X, Y, Z, translation
//   q976..979      light space, by columns, and the scale of the ranges (w); q980.. the lights, by type:
//                  2 ambient (1 qword), 1 directional (2), 128 point (2), 130 spot (3); any other type ends the list
//   q1014 fog and projection, q1018 GIF tag, q1019 colour scale, q1020 light scales
//   q956, q959     GS state sent before each of the two packets; q962 tag, q963..966 the highlight (first program only)
//   q1008..1017    matrix and projection, in a first run only: comeca()
//   vertices       N of 5 qwords from TOP: position, (s, t), colour and normal as integers, and four weights whose low
//                  10 bits say the bone (they are part of the weight, too); without bones, the first 4
// OUTPUT
//   PACKED packets: tag, then (s/w, t/w, 1/w), colour, (x, y, z, fog | no-draw bit) per vertex
// WHAT IS KEPT
//   all of VU memory, word by word: the mesh is left skinned and lit, 4 qwords per vertex, and the colours are lit in
//   groups of four, so that up to three words of colour after the mesh change too, and of normals without bones
//   the matrix and the centre (only written by a first run), the clip flags (not written), vi12..15, pc
//   vf7.w, vf10.w and vf15.w: other programs send them out as the fourth word of their texture coordinates
// WHAT IS NOT KEPT (other registers, flags) keeps the value it had before the lot.
struct MalhaC
{
    static constexpr uint32_t kMax = 43u; // vertices
    static constexpr uint32_t kLugar = 72u; // MalhaF has more of them
    static constexpr uint32_t kLuzes = 8u;
    struct Variante
    {
        uint32_t volta, ficha, saida;  // pc of the entry, what vi15 holds there, q1023.y
        uint32_t tampao[3], quantos;   // output buffers: vi[15 - quantos..14]
        uint32_t maximo;               // vertices
        bool brilho;                   // sends the highlight too
        bool faces;                    // leaves out the triangles that face away
        bool rigida;                   // no bones
        uint8_t custo[3];              // cycles without the lights: the lot, each vertex, each group of four
    };
    static constexpr Variante kVariante[4] = {{0x3a68u, 0x1b0u / 8u, 0x1488u / 8u, {360u, 473u, 586u}, 3u, 36u, true, true, false, {99, 44, 10}},
                                              {0x3c38u, 0x198u / 8u, 0x1420u / 8u, {430u, 565u, 565u}, 2u, 43u, false, true, false, {96, 44, 10}},
                                              {0x28a8u, 0x140u / 8u, 0x0f20u / 8u, {448u, 617u, 786u}, 3u, 56u, true, false, true, {91, 11, 28}},
                                              {0x2b08u, 0x140u / 8u, 0x1180u / 8u, {360u, 473u, 586u}, 3u, 36u, true, false, false, {98, 41, 10}}};
    struct Luz { uint32_t tipo, q; };
    Luz luz[kLuzes];
    uint32_t luzes = 0;
    alignas(16) float px[kLugar], py[kLugar], pz[kLugar], nx[kLugar], ny[kLugar], nz[kLugar];
    alignas(16) float cr[kLugar], cg[kLugar], cb[kLugar], ca[kLugar], q[kLugar];
    __m128 pos[kLugar], nor[kLugar];
    float fimT; // w of the translation of the last vertex
    __m128 setima; // vf7.w, the fourth word of the texture coordinates of the even vertices
    uint32_t onde = 0;     // q1023.y; in a first run, what it will be
    bool primeira = false; // a first run

    // The first run of a mesh: the setup, and the exit that the options in q1023.x ask for; 0: one that is not covered.
    static uint32_t escolhe(const Variante &v, uint32_t x)
    {
        x &= 0xFFFFu;
        return x == 9u ? v.saida : v.brilho ? 0u : x == 8u ? 0x1060u / 8u : x == 10u ? 0x22c8u / 8u : 0u;
    }
    static uint64_t preparo(const Variante &v, uint32_t x) { return !v.faces ? 19u : v.brilho ? 22u : x & 2u ? 20u : x & 1u ? 21u : 20u; }
    static void prepara(const Variante &v, VU1State &s, const float *D, uint32_t saida)
    {
        preparaTela(s, D, {28, 29, 30, 31}, 2);
        s.vf[28][2] = s.vf[29][2] = s.vf[30][2] = s.vf[2][3] = 0.0f;
        s.vi[12] = int32_t(v.brilho ? v.tampao[0] : saida); s.vi[13] = int32_t(v.tampao[v.quantos - 2u]); s.vi[14] = int32_t(v.tampao[v.quantos - 1u]); s.vi[15] = int32_t(v.ficha);
        s.pc = v.volta;
    }
    // Runs `lote` with q1023.y in `onde`, after the setup in a first run. If it refuses, nothing was written.
    template <class F> Motivo comeca(const Variante &v, VU1State &s, const float *D, uint64_t &ciclo, F &&lote)
    {
        primeira = s.pc == 0u;
        onde = primeira ? escolhe(v, hW(D, 1023, 0)) : hW(D, 1023, 1) & 0xFFFFu;
        if (!primeira)
            return lote();
        if (onde == 0u)
            return Opcoes;
        const VU1State antes = s;
        const uint64_t t = ciclo;
        prepara(v, s, D, onde);
        ciclo += preparo(v, hW(D, 1023, 0));
        const Motivo m = lote();
        if (m != Tomado) { s = antes; ciclo = t; }
        return m;
    }

    static __m128 todos(__m128 v, int c) { return MalhaL::todos(v, c); }
    static __m128 qw(const float *D, uint32_t a) { return MalhaL::qw(D, a); }
    static __m128 mais(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
    static __m128 vezes(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
    static __m128 zero() { return _mm_setzero_ps(); }

    // Lots that this code covers. Nothing is written before that.
    Motivo cobre(const Variante &v, const VU1State &s, const float *D, uint32_t top, uint32_t N)
    {
        const auto vi = [&s](uint32_t r) { return uint32_t(s.vi[r]) & 0xFFFFu; };
        if (s.pc != v.volta || vi(15) != v.ficha)
            return Entrada;
        if (N < 3u || N > v.maximo || (!v.rigida && top + 5u * N > v.tampao[0]) || top + 4u * ((N + 3u) & ~3u) > v.tampao[0])
            return Vertices;
        uint32_t vistos = 0;
        for (uint32_t k = 0; k < v.quantos; ++k)
            for (uint32_t b = 0; b < v.quantos; ++b)
                vistos |= uint32_t(vi(15u - v.quantos + k) == v.tampao[b]) << b;
        if (vistos != (1u << v.quantos) - 1u || (hW(D, 1023, 0) & 0xFFFFu) != 9u || onde != v.saida || (v.faces && (hW(D, 1023, 2) & 0xFFFFu) != 0u) ||
            (hW(D, 1020, 3) & 0x7FFFFFFFu) != 0u || hW(D, 1018, 1) >> 26 != 0xCu || (hW(D, 1014, 2) & 0x7F800000u) == 0u)
            return Opcoes;
        if (v.brilho && (hW(D, 962, 1) >> 26 != 0xCu || hTamanho(D, 956) != 3u || hTamanho(D, 959) > 3u)) // the glow: what is after it waits for q956
            return Opcoes;
        if ((hW(D, 980, 3) & 0xFFFFu) == 0u) // not lit: another path
            return Opcoes;
        return lista(D) ? Tomado : Opcoes;
    }
    // The lights, from q980. False: more than kLuzes, or one of type 129.
    bool lista(const float *D)
    {
        luzes = 0;
        for (uint32_t a = 980u;;)
        {
            const uint32_t tipo = hW(D, a, 3) & 0xFFFFu;
            if (tipo == 129u) return false;
            if (tipo != 1u && tipo != 2u && tipo != 128u && tipo != 130u) return true;
            if (luzes == kLuzes) return false;
            luz[luzes++] = {tipo, a};
            a += tipo == 2u ? 1u : tipo == 130u ? 3u : 2u;
        }
    }

    // Positions and normals by the four bones of each vertex. False: a value that is not a finite number, or a bone out of the memory,
    // or on q1023, which the first pass writes before; those lots are left to the recompiled program. A weight of 0 may point to what an
    // old packet left, which is not a number, and the VU has none of those: then again, with the bones as it reads them.
    bool ossos(const float *D, uint32_t top, uint32_t N) { return porOssos<false>(D, top, N) || porOssos<true>(D, top, N); }
    template <bool limita> bool porOssos(const float *D, uint32_t top, uint32_t N)
    {
        const auto osso = [](const float *p) { return limita ? hFin(_mm_loadu_ps(p)) : _mm_loadu_ps(p); };
        const float *p = D + 4u * top;
        const __m128 fracao = _mm_set1_ps(0.0078125f);
        __m128 soma = zero();
        __m128i maior = _mm_setzero_si128(), anterior = _mm_set1_epi32(-1);
        __m128 X = zero(), Y = X, Z = X, T = X;
        for (uint32_t i = 0; i < N; ++i, p += 20)
        {
            const __m128i crus = _mm_loadu_si128(reinterpret_cast<const __m128i *>(p + 16)), indices = _mm_and_si128(crus, _mm_set1_epi32(0x3FF));
            if (_mm_movemask_epi8(_mm_cmpeq_epi32(crus, anterior)) != 0xFFFF)
            {
                anterior = crus;
                maior = _mm_max_epi32(maior, indices);
                const __m128 pesos = _mm_castsi128_ps(crus), a = todos(pesos, 0), b = todos(pesos, 1), c = todos(pesos, 2), d = todos(pesos, 3);
                const float *const o = D + 4u * 696u, *const A = o + 4u * (uint32_t(_mm_cvtsi128_si32(indices)) & 0x1FFu), *const B = o + 4u * (uint32_t(_mm_extract_epi32(indices, 1)) & 0x1FFu);
                const float *const C = o + 4u * (uint32_t(_mm_extract_epi32(indices, 2)) & 0x1FFu), *const E = o + 4u * (uint32_t(_mm_extract_epi32(indices, 3)) & 0x1FFu);
                const auto coluna = [&](uint32_t k) { return mais(mais(mais(vezes(osso(A + k), a), vezes(osso(B + k), b)), vezes(osso(C + k), c)), vezes(osso(E + k), d)); };
                X = coluna(0); Y = coluna(4); Z = coluna(8); T = coluna(12);
            }
            const __m128 v = i == 0 ? _mm_loadu_ps(p) : mais(_mm_loadu_ps(p), zero()), n = vezes(_mm_cvtepi32_ps(_mm_loadu_si128(reinterpret_cast<const __m128i *>(p + 12))), fracao);
            pos[i] = mais(mais(mais(T, vezes(X, todos(v, 0))), vezes(Y, todos(v, 1))), vezes(Z, todos(v, 2)));
            nor[i] = mais(mais(vezes(X, todos(n, 0)), vezes(Y, todos(n, 1))), vezes(Z, todos(n, 2)));
            soma = mais(soma, mais(vezes(pos[i], zero()), vezes(nor[i], zero()))); // infinity and NaN stay NaN
        }
        fimT = hS(T, 3);
        return _mm_movemask_ps(_mm_cmpunord_ps(soma, soma)) == 0 && _mm_movemask_epi8(_mm_cmpgt_epi32(maior, _mm_set1_epi32(323))) == 0;
    }

    // The same without bones, from vertices of 4 qwords, with the normals of the whole group.
    bool rigida(const float *D, uint32_t top, uint32_t N, uint32_t G)
    {
        const float *p = D + 4u * top;
        const __m128 fracao = _mm_set1_ps(0.0078125f);
        __m128 soma = zero();
        for (uint32_t i = 0; i < G; ++i, p += 16)
        {
            pos[i] = i < N ? mais(_mm_loadu_ps(p), zero()) : zero();
            nor[i] = vezes(_mm_cvtepi32_ps(_mm_loadu_si128(reinterpret_cast<const __m128i *>(p + 12))), fracao);
            soma = mais(soma, vezes(pos[i], zero()));
        }
        return (_mm_movemask_ps(_mm_cmpunord_ps(soma, soma)) & 7) == 0;
    }

    static void colunas(const __m128 *v, float *x, float *y, float *z)
    {
        __m128 a = v[0], b = v[1], c = v[2], d = v[3];
        _MM_TRANSPOSE4_PS(a, b, c, d);
        _mm_store_ps(x, a); _mm_store_ps(y, b); _mm_store_ps(z, c);
    }
    // By columns, in groups of four. What comes after the last vertex is what the memory holds there.
    void separa(const float *D, uint32_t top, uint32_t N, uint32_t G, uint32_t passo = 5u)
    {
        __m128 cor[4];
        const uint32_t inteiros = passo == 4u ? G : N; // the colours that are still integers
        for (uint32_t i = inteiros; i < G; ++i) { pos[i] = zero(); nor[i] = qw(D, top + 4u * i + 3u); }
        for (uint32_t i = 0; i < G; i += 4)
        {
            colunas(pos + i, px + i, py + i, pz + i);
            colunas(nor + i, nx + i, ny + i, nz + i);
            for (uint32_t k = 0; k < 4u; ++k)
                cor[k] = i + k < inteiros ? _mm_cvtepi32_ps(_mm_loadu_si128(reinterpret_cast<const __m128i *>(D + 4u * (top + passo * (i + k) + 2u)))) : qw(D, top + 4u * (i + k) + 2u);
            _MM_TRANSPOSE4_PS(cor[0], cor[1], cor[2], cor[3]);
            _mm_store_ps(cr + i, cor[0]); _mm_store_ps(cg + i, cor[1]); _mm_store_ps(cb + i, cor[2]); _mm_store_ps(ca + i, cor[3]);
        }
    }

    struct Vetor { __m128 x, y, z; };
    static Vetor abre(__m128 v) { return {todos(v, 0), todos(v, 1), todos(v, 2)}; }
    static __m128 inverso(__m128 v) { return hFin(_mm_div_ps(_mm_set1_ps(1.0f), v)); }

    // The lights, in the order of the list. vf7.w: what the last spot leaves there.
    void ilumina(VU1State &s, const float *D, uint32_t N, uint32_t G)
    {
        const __m128 escalas = qw(D, 1020), l0 = qw(D, 976), l1 = qw(D, 977), l2 = qw(D, 978), l3 = qw(D, 979);
        const auto gira = [&](__m128 v) { return mais(mais(vezes(l0, todos(v, 0)), vezes(l1, todos(v, 1))), vezes(l2, todos(v, 2))); };
        alignas(16) static constexpr uint32_t kFim[7] = {~0u, ~0u, ~0u, ~0u, 0u, 0u, 0u}; // lanes of the last group
        const __m128 fim = _mm_castsi128_ps(_mm_loadu_si128(reinterpret_cast<const __m128i *>(kFim + (G - N))));
        const auto guarda = [&](uint32_t i, float *onde, __m128 novo, __m128 velho) { _mm_store_ps(onde + i, i + 4u < G ? novo : _mm_blendv_ps(velho, novo, fim)); };
        setima = _mm_load_ss(&s.vf[7][3]);
        for (uint32_t l = 0; l < luzes; ++l)
        {
            const uint32_t a = luz[l].q, tipo = luz[l].tipo;
            const __m128 crua = qw(D, a);
            if (tipo == 2u)
            {
                const Vetor c = abre(vezes(crua, todos(escalas, 0)));
                for (uint32_t i = 0; i < G; i += 4)
                {
                    _mm_store_ps(cr + i, mais(_mm_load_ps(cr + i), c.x)); _mm_store_ps(cg + i, mais(_mm_load_ps(cg + i), c.y)); _mm_store_ps(cb + i, mais(_mm_load_ps(cb + i), c.z));
                }
                continue;
            }
            const Vetor c = abre(vezes(crua, todos(escalas, 2)));
            const __m128 segundo = qw(D, a + 1u), girado = gira(segundo);
            if (tipo == 1u)
            {
                const Vetor d = abre(vezes(girado, _mm_sub_ps(zero(), todos(l3, 3))));
                for (uint32_t i = 0; i < G; i += 4)
                {
                    const __m128 e = vezes(_mm_load_ps(nx + i), d.x), f = vezes(_mm_load_ps(ny + i), d.y), g = vezes(_mm_load_ps(nz + i), d.z);
                    // each vertex of a group adds the three products in an order of its own
                    const __m128 soma = mais(mais(_mm_blend_ps(e, f, 12), _mm_blend_ps(g, f, 2)), _mm_blend_ps(_mm_blend_ps(e, f, 1), g, 2));
                    const __m128 luz = _mm_max_ps(soma, zero());
                    const auto poe = [&](float *cor, __m128 k) { _mm_store_ps(cor + i, mais(mais(_mm_load_ps(cor + i), zero()), vezes(k, luz))); };
                    poe(cr, c.x); poe(cg, c.y); poe(cb, c.z);
                }
                continue;
            }
            const Vetor onde = abre(mais(girado, l3));
            const __m128 perda = _mm_sub_ps(zero(), inverso(vezes(todos(segundo, 3), todos(l0, 3))));
            if (tipo == 128u)
            {
                for (uint32_t i = 0; i < G; i += 4)
                {
                    const __m128 x = _mm_sub_ps(onde.x, _mm_load_ps(px + i)), y = _mm_sub_ps(onde.y, _mm_load_ps(py + i)), z = _mm_sub_ps(onde.z, _mm_load_ps(pz + i));
                    const __m128 perto = inverso(_mm_sqrt_ps(mais(mais(vezes(x, x), vezes(z, z)), vezes(y, y))));
                    const __m128 frente = _mm_max_ps(mais(mais(vezes(x, _mm_load_ps(nx + i)), vezes(z, _mm_load_ps(nz + i))), vezes(y, _mm_load_ps(ny + i))), zero());
                    const auto poe = [&](float *cor, __m128 k) { const __m128 v = vezes(k, frente), era = _mm_load_ps(cor + i); guarda(i, cor, _mm_max_ps(mais(mais(mais(era, zero()), vezes(v, perda)), vezes(v, perto)), era), era); };
                    poe(cr, c.x); poe(cg, c.y); poe(cb, c.z);
                }
                continue;
            }
            const __m128 terceiro = qw(D, a + 2u), abertura = mais(l3, vezes(terceiro, l3)); // w
            setima = _mm_shuffle_ps(abertura, abertura, 0xFF);
            const __m128 borda = hErcpr(hS(abertura, 3)), eixo = vezes(_mm_blend_ps(gira(terceiro), terceiro, 8), todos(l3, 3)), base = vezes(todos(eixo, 3), borda);
            const Vetor e = abre(eixo);
            for (uint32_t i = 0; i < G; i += 4)
            {
                const __m128 x = _mm_sub_ps(onde.x, _mm_load_ps(px + i)), y = _mm_sub_ps(onde.y, _mm_load_ps(py + i)), z = _mm_sub_ps(onde.z, _mm_load_ps(pz + i));
                const __m128 perto = inverso(_mm_sqrt_ps(mais(mais(vezes(x, x), vezes(z, z)), vezes(y, y))));
                const __m128 frente = _mm_max_ps(mais(mais(vezes(x, _mm_load_ps(nx + i)), vezes(z, _mm_load_ps(nz + i))), vezes(y, _mm_load_ps(ny + i))), zero());
                const __m128 desvio = vezes(mais(mais(vezes(x, e.x), vezes(z, e.z)), vezes(y, e.y)), perto);
                const __m128 cone = _mm_max_ps(_mm_sub_ps(base, vezes(borda, desvio)), zero());
                const auto poe = [&](float *cor, __m128 k) { const __m128 v = vezes(k, frente), era = _mm_load_ps(cor + i); guarda(i, cor, mais(mais(era, zero()), vezes(_mm_max_ps(mais(vezes(v, perda), vezes(v, perto)), zero()), cone)), era); };
                poe(cr, c.x); poe(cg, c.y); poe(cb, c.z);
            }
        }
        _mm_store_ss(&s.vf[7][3], setima);
        const __m128 k = qw(D, 1019), teto = _mm_set1_ps(255.0f);
        const auto fecha = [&](float *cor, __m128 e) { for (uint32_t i = 0; i < G; i += 4) _mm_store_ps(cor + i, vezes(_mm_min_ps(_mm_load_ps(cor + i), teto), e)); };
        fecha(cr, todos(k, 0)); fecha(cg, todos(k, 1)); fecha(cb, todos(k, 2)); fecha(ca, todos(k, 3));
    }

    // The mesh as the program leaves it: 4 qwords per vertex, over the 5 it came in.
    // The coordinates of the texture go through a sum with zero, but for the first vertex.
    void deixa(float *D, uint32_t top, uint32_t N, uint32_t G) const
    {
        float *p = D + 4u * top;
        const float *st = p + 4;
        for (uint32_t i = 0; i < G; i += 4)
        {
            __m128 a = _mm_load_ps(cr + i), b = _mm_load_ps(cg + i), c = _mm_load_ps(cb + i), d = _mm_load_ps(ca + i);
            _MM_TRANSPOSE4_PS(a, b, c, d);
            const __m128 cor[4] = {a, b, c, d};
            for (uint32_t k = 0; k < 4u; ++k, p += 16, st += 20)
            {
                if (i + k < N)
                {
                    const __m128 t = i + k == 0 ? _mm_loadu_ps(st) : mais(hFin(_mm_loadu_ps(st)), zero());
                    _mm_storeu_ps(p, pos[i + k]); _mm_storeu_ps(p + 4, t); _mm_storeu_ps(p + 12, nor[i + k]);
                }
                _mm_storeu_ps(p + 8, cor[k]);
            }
        }
    }

    // Without bones only the colours and the normals change.
    void deixaRigida(float *D, uint32_t top, uint32_t G) const
    {
        float *p = D + 4u * top + 8u;
        for (uint32_t i = 0; i < G; i += 4)
        {
            __m128 a = _mm_load_ps(cr + i), b = _mm_load_ps(cg + i), c = _mm_load_ps(cb + i), d = _mm_load_ps(ca + i);
            _MM_TRANSPOSE4_PS(a, b, c, d);
            const __m128 cor[4] = {a, b, c, d};
            for (uint32_t k = 0; k < 4u; ++k, p += 16) { _mm_storeu_ps(p, cor[k]); _mm_storeu_ps(p + 4, nor[i + k]); }
        }
    }

    // Both packets, whole groups of four vertices; `outro` is null without the highlight.
    template <bool faces> void escreve(const VU1State &s, const float *D, uint32_t top, uint32_t N, float *saida, float *outro)
    {
        const __m128 nevoa = qw(D, 1014), k = todos(nevoa, 2), centro = hFin(_mm_loadu_ps(s.vf[2])), minimo = vezes(todos(nevoa, 3), k), maximo = mais(_mm_set1_ps(255.0f), minimo);
        const __m128 mx = mais(hFin(_mm_loadu_ps(s.vf[28])), zero()), my = mais(hFin(_mm_loadu_ps(s.vf[29])), zero()), mz = mais(hFin(_mm_loadu_ps(s.vf[30])), zero()), mt = mais(hFin(_mm_loadu_ps(s.vf[31])), zero());
        const auto w = [&](const float *v) { return vezes(todos(hFin(_mm_loadu_ps(v)), 3), k); };
        const __m128 xw = w(s.vf[28]), yw = w(s.vf[29]), zw = w(s.vf[30]), tw = w(s.vf[31]);
        const Vetor x = abre(mx), y = abre(my), z = abre(mz), t = abre(mt), menos = abre(_mm_sub_ps(zero(), centro));
        const __m128 corte = _mm_sub_ps(minimo, _mm_set1_ps(2048.5f)), teto = _mm_set1_ps(255.0f);
        // the fourth word of the texture coordinates; without the test of the faces, colours that the lights read ahead
        const float *const adiante = D + 4u * (top + 4u * ((N + 3u) & ~3u) + 2u) + 3u;
        __m128 quarta = faces ? _mm_unpacklo_ps(setima, _mm_load_ss(D + 4u * 976u + 3u)) : _mm_unpacklo_ps(_mm_load_ss(adiante + 48), _mm_min_ss(hNorm(_mm_load_ss(adiante)), teto));
        quarta = _mm_movelh_ps(quarta, quarta);
        const Vetor bx = abre(qw(D, 963)), by = abre(qw(D, 964)), bz = abre(qw(D, 965));
        const __m128 desloca = qw(D, 966), realce = todos(qw(D, 965), 3), gx = _mm_sub_ps(zero(), todos(desloca, 2)), gy = _mm_sub_ps(zero(), todos(desloca, 3));
        __m128 ultimoX = zero(), ultimoY = zero(), ax = zero(), ay = zero(), visiveis = _mm_castsi128_ps(_mm_setr_epi32(0, 0, -1, -1));
        const float *v = D + 4u * top;
        saida += 4; if (outro) outro += 4;
        for (uint32_t i = 0; i < N; i += 4, v += 64, saida += 48)
        {
            const __m128 X = _mm_load_ps(px + i), Y = _mm_load_ps(py + i), Z = _mm_load_ps(pz + i);
            const __m128 W = mais(mais(mais(tw, vezes(xw, X)), vezes(yw, Y)), vezes(zw, Z)), Q = hFin(_mm_div_ps(k, W));
            const __m128 sx = vezes(mais(mais(mais(t.x, vezes(x.x, X)), vezes(y.x, Y)), vezes(z.x, Z)), Q), sy = vezes(mais(mais(mais(t.y, vezes(x.y, X)), vezes(y.y, Y)), vezes(z.y, Z)), Q), sz = vezes(mais(t.z, vezes(z.z, Z)), Q);
            __m128 subtrai = minimo;
            if constexpr (faces)
            {
                // the triangle that vertex i closes, by the side it shows
                const auto antes = [](__m128 agora, __m128 ultimo) { return _mm_castsi128_ps(_mm_alignr_epi8(_mm_castps_si128(agora), _mm_castps_si128(ultimo), 12)); };
                const auto lado = [](__m128 agora, __m128 era) { return _mm_sub_ps(_mm_blend_ps(era, agora, 10), _mm_blend_ps(agora, era, 10)); };
                const __m128 dx = lado(sx, antes(sx, ultimoX)), dy = lado(sy, antes(sy, ultimoY)), ex = antes(dx, ax), ey = antes(dy, ay);
                const __m128 m = vezes(ex, dy), n = vezes(dx, ey);
                const __m128 costas = _mm_and_ps(_mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(_mm_sub_ps(_mm_blend_ps(m, n, 10), _mm_blend_ps(n, m, 10))), 31)), visiveis);
                ultimoX = sx; ultimoY = sy; ax = dx; ay = dy; visiveis = _mm_castsi128_ps(_mm_set1_epi32(-1));
                subtrai = _mm_blendv_ps(minimo, corte, costas);
            }
            __m128 a = hFtoi(_mm_sub_ps(sx, menos.x), 16.0f), b = hFtoi(_mm_sub_ps(sy, menos.y), 16.0f), c = hFtoi(_mm_sub_ps(sz, menos.z), 16.0f);
            __m128 d = hFtoi(_mm_sub_ps(_mm_min_ps(_mm_max_ps(W, minimo), maximo), subtrai), 16.0f);
            _MM_TRANSPOSE4_PS(a, b, c, d);
            const __m128 st01 = _mm_unpacklo_ps(_mm_loadu_ps(v + 4), _mm_loadu_ps(v + 20)), st23 = _mm_unpacklo_ps(_mm_loadu_ps(v + 36), _mm_loadu_ps(v + 52));
            __m128 e = vezes(hFin(_mm_movelh_ps(st01, st23)), Q), f = vezes(hFin(_mm_movehl_ps(st23, st01)), Q), g = Q, h = quarta;
            _MM_TRANSPOSE4_PS(e, f, g, h);
            const __m128 R = _mm_load_ps(cr + i), Gr = _mm_load_ps(cg + i), B = _mm_load_ps(cb + i), A = hFtoi(_mm_load_ps(ca + i), 1.0f);
            __m128 r0 = hFtoi(R, 1.0f), r1 = hFtoi(Gr, 1.0f), r2 = hFtoi(B, 1.0f), r3 = A;
            _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
            // never past the last vertex: the next buffer may start there
            const auto entrega = [&](float *p, const auto &grava) {
                if (i + 4u <= N) { grava(p); return; }
                alignas(16) float sobra[48];
                grava(sobra);
                std::memcpy(p, sobra, 48u * (N - i));
            };
            const auto poe = [&](float *p) {
                _mm_storeu_ps(p, e); _mm_storeu_ps(p + 4, r0); _mm_storeu_ps(p + 8, a); _mm_storeu_ps(p + 12, f); _mm_storeu_ps(p + 16, r1); _mm_storeu_ps(p + 20, b);
                _mm_storeu_ps(p + 24, g); _mm_storeu_ps(p + 28, r2); _mm_storeu_ps(p + 32, c); _mm_storeu_ps(p + 36, h); _mm_storeu_ps(p + 40, r3); _mm_storeu_ps(p + 44, d);
            };
            entrega(saida, poe);
            if (!outro)
                continue;
            const __m128 NX = _mm_load_ps(nx + i), NY = _mm_load_ps(ny + i), NZ = _mm_load_ps(nz + i);
            e = vezes(_mm_sub_ps(mais(mais(vezes(bx.x, NX), vezes(by.x, NY)), vezes(bz.x, NZ)), todos(desloca, 0)), vezes(gx, Q));
            f = vezes(_mm_sub_ps(mais(mais(vezes(bx.y, NX), vezes(by.y, NY)), vezes(bz.y, NZ)), todos(desloca, 1)), vezes(gy, Q));
            g = Q; h = quarta;
            _MM_TRANSPOSE4_PS(e, f, g, h);
            r0 = hFtoi(_mm_min_ps(vezes(R, realce), teto), 1.0f); r1 = hFtoi(_mm_min_ps(vezes(Gr, realce), teto), 1.0f); r2 = hFtoi(_mm_min_ps(vezes(B, realce), teto), 1.0f); r3 = A;
            _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
            entrega(outro, poe);
            outro += 48;
        }
    }

    // vf10.w: the program works ahead of itself, so it is the fog of one more vertex, from what is left after the mesh.
    static void resto(VU1State &s, const float *D, uint32_t top, uint32_t N)
    {
        const __m128 nevoa = qw(D, 1014), k = todos(nevoa, 2), p = qw(D, top + 4u * (N | 1u));
        const auto w = [&](int c) { return vezes(todos(hFin(_mm_loadu_ps(s.vf[c])), 3), k); };
        const __m128 W = mais(mais(mais(w(31), vezes(w(28), todos(p, 0))), vezes(w(29), todos(p, 1))), vezes(w(30), todos(p, 2)));
        _mm_store_ss(&s.vf[10][3], _mm_max_ps(W, vezes(todos(nevoa, 3), k)));
    }
    static void etiqueta(float *D, uint32_t b, uint32_t N, uint32_t molde)
    {
        MalhaL::limpa(b, 3u * N + 1u);
        const uint32_t n = 0x8000u | N; // end of packet, N vertices
        std::memcpy(D + 4u * b, &n, 4);
        std::memcpy(D + 4u * b + 1u, D + 4u * molde + 1u, 12);
    }

    // Cycles up to the first XGKICK: the skinning and the projection, and each light on its own.
    uint64_t ciclos(const Variante &v, uint32_t N) const
    {
        return v.custo[0] + v.custo[1] * N + v.custo[2] * ((N + 3u) / 4u) + dasLuzes(N);
    }
    uint64_t dasLuzes(uint32_t N) const
    {
        const uint32_t grupos = (N + 3u) / 4u;
        uint64_t t = 0;
        for (uint32_t l = 0; l < luzes; ++l)
            t += luz[l].tipo == 2u ? 14u + 10u * grupos : luz[l].tipo == 1u ? 25u + 22u * grupos : luz[l].tipo == 128u ? 40u + 13u * N : 45u + 20u * N;
        return t;
    }
    // From the state to its packet, from the first packet to the state of the highlight, and after the last XGKICK (the
    // end of the run waits for the packet, which is longer).
    static constexpr uint64_t kEntre = 4u, kDepois = 3u;
    static uint64_t brilho(uint32_t N) { return 19u + 9u * N; }

    // ---- What is kept, for PS2X_VU_HLE_VERIFY ----
    static constexpr bool ficaVf(int r, int c) { return r == 0 || r == 2 || r >= 28 || ((r == 7 || r == 10 || r == 15) && c == 3); }
    static constexpr bool ficaVi(int r) { return r == 0 || r >= 12; }
    // All of the memory. `doLote`: what the lot wrote whole; the colours after the mesh depend on what was there.
    static bool fica(const Variante &v, const VU1State &s, uint32_t top, uint32_t N, uint32_t q, uint32_t c, bool &doLote)
    {
        const auto pacote = [&](int r) { const uint32_t b = uint32_t(s.vi[r]) & 0xFFFFu; return q >= b && q <= b + 3u * N; };
        doLote = (q >= top && q < top + 4u * N && (!v.rigida || ((q - top) & 3u) >= 2u)) || pacote(13) || (v.brilho && pacote(12));
        return true;
    }

    // `kick(cycle, q)` sends the packet at qword q, after the one in progress, and returns the cycle when it could.
    template <class Kick> Motivo desenha(const Variante &v, VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint64_t &ciclo, Kick &&kick)
    {
        float *const D = reinterpret_cast<float *>(mem);
        return comeca(v, s, D, ciclo, [&] { return lote(v, s, D, top, N, ciclo, kick); });
    }
    template <class Kick> Motivo lote(const Variante &v, VU1State &s, float *D, uint32_t top, uint32_t N, uint64_t &ciclo, Kick &&kick)
    {
        if (const Motivo m = cobre(v, s, D, top, N); m != Tomado)
            return m;
        const uint32_t G = (N + 3u) & ~3u;
        if (!(v.rigida ? rigida(D, top, N, G) : ossos(D, top, N)))
            return Opcoes;
        if (primeira)
            hIs(D, 1023, 1, onde);
        separa(D, top, N, G, v.rigida ? 4u : 5u);
        ilumina(s, D, N, G);
        if (v.rigida) deixaRigida(D, top, G);
        else deixa(D, top, N, G);
        if (v.faces) resto(s, D, top, N);
        else _mm_store_ss(&s.vf[10][3], _mm_sub_ss(zero(), hFin(_mm_load_ss(D + 4u * 979u + 3u))));
        const uint32_t a = uint32_t(s.vi[12]) & 0xFFFFu, b = uint32_t(s.vi[13]) & 0xFFFFu, c = uint32_t(s.vi[14]) & 0xFFFFu;
        etiqueta(D, c, N, 1018u);
        if (v.brilho)
            etiqueta(D, a, N, 962u);
        float *const outro = v.brilho ? D + 4u * a : nullptr;
        if (v.faces) escreve<true>(s, D, top, N, D + 4u * c, outro);
        else escreve<false>(s, D, top, N, D + 4u * c, outro);
        // What is read ahead of the mesh, after the packets: the longest mesh without bones ends where one of them starts.
        // vf14.z: the last colour loaded there. With 3 vertices that is the one from before the loop, already converted.
        __m128 cor = qw(D, top + 4u * (v.brilho ? (N & ~1u) - 1u : N + (N & 1u) - 1u) + 2u);
        if (v.brilho && N == 3u) cor = hFtoi(cor, 1.0f);
        const float z = hS(cor, 2);
        MalhaL::poeCatorze(s, v.faces ? &z : D + 4u * (top + 4u * (N | 1u) + 2u) + 2u);
        // vf15.w: read ahead by the skinning, or the alpha of the vertex after the mesh, or of the last one, already converted.
        std::memcpy(&s.vf[15][3], D + 4u * (top + (!v.brilho ? 4u * G + 14u : 4u * (N - (N & 1u)) + 2u)) + 3u, 4);
        if (v.brilho && (N & 1u) != 0u) _mm_store_ss(&s.vf[15][3], hFtoi(_mm_load_ss(&s.vf[15][3]), 1.0f));
        uint64_t t = ciclo + ciclos(v, N);
        if (v.brilho)
        {
            t = kick(t, 959u);
            t = kick(t + kEntre, c);
            t = kick(t + brilho(N), 956u);
            t = kick(t + kEntre, a);
            s.vi[12] = int32_t(c); s.vi[13] = int32_t(a); s.vi[14] = int32_t(b);
        }
        else
        {
            t = kick(t, c);
            s.vi[12] = int32_t(v.saida); s.vi[13] = int32_t(c); s.vi[14] = int32_t(b);
        }
        ciclo = t + kDepois;
        return Tomado;
    }
};

// Skinned and lit meshes with one packet (the program S, that waits at 0x2d78), in plain C++. The skinning and the
// lights are the ones of MalhaC; what changes is the exit, by the address in q1023.y:
//   0x1120  fog, no clip test, every triangle drawn
//   0x1000  the same without fog
//   0x15d0  fog by another slope, and the test against the screen volume: a mesh outside one plane is not sent
//           and one that crosses it goes triangle by triangle, cut by the six planes
// Left to the translated program: blended vertices (q1020.w), the light 129, the exits 0x12a0 and 0x13e8, and a
// triangle that crosses all six planes, whose scratch would run into the bones.
//
// INPUT
//   as in MalhaC, without the highlight; q1021/q1022 screen volume (0x15d0)
//   q980.w = 0: no lights at all, the colour of the vertex times q1019
// OUTPUT
//   one PACKED packet: tag, then (s/w, t/w, 1/w), colour, (x, y, z, fog) per vertex; none if the mesh is outside
//   a mesh that is cut: as many as it takes, closed at 20 vertices or more; none if nothing is left
// WHAT IS KEPT
//   all of VU memory, word by word: the mesh is left skinned and lit, 4 qwords per vertex; without lights the normals are
//   not written; 0x15d0 leaves x, y, 0 and w of the projected vertices in place of the positions, and the tag in both
//   buffers
//   a mesh that is cut leaves both buffers, with the scratch of the original in them, as MalhaL does: see MalhaL::solta()
//   the fourth word of the texture coordinates in the packet: quartas(). Without lights 0x1120 takes the one of the odd
//   vertices from vf16.w, which no program of this file keeps: no such lot was seen
//   vf7.w and vf10.w, as MalhaL
//   the matrix and the centre (not written), vi12..15, pc
//   the clip flags: 0x15d0 tests one vertex more than the mesh has, with what is in memory after it
// WHAT IS NOT KEPT (other registers, flags) keeps the value it had before the lot.
struct MalhaS : MalhaC
{
    static constexpr uint32_t kVolta = 0x2d78u, kFicha = 0x138u / 8u, kTampao[2] = {430u, 565u};
    using Corte = MalhaL::Corte;
    static constexpr Corte kCorte = {63u, 20u, 696u - kTampao[1] - 63u - 5u};
    enum Saida { Simples, Nevoa, Testada, SaidaFim };
    static constexpr uint32_t kSaida[SaidaFim] = {0x1000u / 8u, 0x1120u / 8u, 0x15d0u / 8u};
    alignas(16) float tx[kLugar], ty[kLugar], tw[kLugar]; // clip space, for 0x15d0
    uint8_t sai[kLugar]; // its clip flags
    float par15 = 0.0f;    // w of the last even vertex that it tested, which may be the one after the mesh
    Saida saida = SaidaFim;
    bool comLuz = false;

    // The first run of a mesh: the setup, and the exit that the options in q1023.x ask for.
    static uint64_t preparo(uint32_t x) { return (x & 2u) == 0u ? (x & 1u ? 18u : 19u) : 21u; }
    static void prepara(VU1State &s, const float *D)
    {
        preparaTela(s, D, {28, 29, 30, 31}, 2);
        s.vf[28][2] = s.vf[29][2] = s.vf[30][2] = s.vf[2][3] = 0.0f;
        s.vi[13] = int32_t(kTampao[0]); s.vi[14] = int32_t(kTampao[1]); s.vi[15] = int32_t(kFicha);
        s.pc = kVolta;
    }
    static uint32_t escolhe(uint32_t x)
    {
        return x & 2u ? x & 8u ? x & 4u ? 1077u : 0x15d0u / 8u : x & 1u ? 0x13e8u / 8u : 0x12a0u / 8u : x & 1u ? 0x1120u / 8u : 0x1000u / 8u;
    }

    // Lots that this code covers. Nothing is written before that.
    bool cobre(const VU1State &s, const float *D, uint32_t top, uint32_t N)
    {
        const uint32_t a = uint32_t(s.vi[13]) & 0xFFFFu, b = uint32_t(s.vi[14]) & 0xFFFFu; // the two output buffers
        if (s.pc != kVolta || (uint32_t(s.vi[15]) & 0xFFFFu) != kFicha || N < 3u || N > kMax || top + 5u * N > kTampao[0] || top + 4u * ((N + 3u) & ~3u) > kTampao[0])
            return false;
        if (!((a == kTampao[0] && b == kTampao[1]) || (a == kTampao[1] && b == kTampao[0])) || hW(D, 1018, 1) >> 26 != 0xCu || (hW(D, 1020, 3) & 0x7FFFFFFFu) != 0u)
            return false;
        saida = Simples;
        while (saida != SaidaFim && kSaida[saida] != onde)
            saida = Saida(saida + 1);
        if (saida == SaidaFim || (saida == Nevoa && (hW(D, 1014, 2) & 0x7F800000u) == 0u))
            return false;
        luzes = 0;
        comLuz = (hW(D, 980, 3) & 0xFFFFu) != 0u;
        return !comLuz || lista(D);
    }

    // Clip space, and where the mesh is: all of it outside one plane, all of it inside, or cut. `marcas`: the clip flags after it.
    // Fora: cut, with a triangle whose scratch in the original runs into the bones: see MalhaL::cabe().
    Lote testa(const VU1State &s, const float *D, uint32_t top, uint32_t N, uint32_t &marcas)
    {
        const Vetor x = abre(hFin(_mm_loadu_ps(s.vf[28]))), y = abre(hFin(_mm_loadu_ps(s.vf[29]))), z = abre(hFin(_mm_loadu_ps(s.vf[30]))), t = abre(hFin(_mm_loadu_ps(s.vf[31])));
        const auto w = [&s](int r) { return todos(hFin(_mm_loadu_ps(s.vf[r])), 3); };
        const __m128 xw = w(28), yw = w(29), zw = w(30), t3 = w(31), c21 = qw(D, 1021), c22 = qw(D, 1022);
        const __m128 kx = todos(c21, 1), ky = todos(c22, 1), kz = todos(c22, 2), oz = todos(c21, 2), sinal = _mm_set1_ps(-0.0f);
        const auto linha = [](__m128 t, __m128 a, __m128 b, __m128 c, __m128 X, __m128 Y, __m128 Z) { return mais(mais(mais(t, vezes(a, X)), vezes(b, Y)), vezes(c, Z)); };
        const auto fora = [&](__m128 X, __m128 Y, __m128 W, __m128 (&f)[6]) {
            const __m128 l = _mm_andnot_ps(sinal, W), n = _mm_or_ps(sinal, W), a = vezes(X, kx), b = vezes(Y, ky), c = mais(oz, vezes(kz, W));
            f[0] = _mm_cmpgt_ps(a, l); f[1] = _mm_cmplt_ps(a, n); f[2] = _mm_cmpgt_ps(b, l); f[3] = _mm_cmplt_ps(b, n); f[4] = _mm_cmpgt_ps(c, l); f[5] = _mm_cmplt_ps(c, n);
        };
        uint64_t plano[6]{}, algum = 0u; // bit i: vertex i
        __m128 f[6];
        for (uint32_t i = 0; i < N; i += 4)
        {
            const __m128 X = _mm_load_ps(px + i), Y = _mm_load_ps(py + i), Z = _mm_load_ps(pz + i);
            const __m128 a = linha(t.x, x.x, y.x, z.x, X, Y, Z), b = linha(t.y, x.y, y.y, z.y, X, Y, Z), c = linha(t3, xw, yw, zw, X, Y, Z);
            _mm_store_ps(tx + i, a); _mm_store_ps(ty + i, b); _mm_store_ps(tw + i, c);
            fora(a, b, c, f);
            for (int k = 0; k < 6; ++k) plano[k] |= uint64_t(uint32_t(_mm_movemask_ps(f[k]))) << i;
        }
        const Vetor resto = abre(qw(D, top + 4u * N));
        par15 = N & 1u ? tw[N - 1u] : hS(linha(t3, xw, yw, zw, resto.x, resto.y, resto.z), 0);
        fora(linha(t.x, x.x, y.x, z.x, resto.x, resto.y, resto.z), linha(t.y, x.y, y.y, z.y, resto.x, resto.y, resto.z), linha(t3, xw, yw, zw, resto.x, resto.y, resto.z), f);
        const uint64_t malha = (1ull << N) - 1u, longe = plano[4], perto = plano[5];
        bool descarta = false;
        for (int k = 0; k < 6; ++k)
        {
            plano[k] &= malha;
            for (uint32_t i = 0; i < N; ++i) sai[i] = uint8_t((sai[i] & ((1u << k) - 1u)) | uint32_t(plano[k] >> i & 1u) << k);
            algum |= plano[k];
            descarta |= plano[k] == malha;
            plano[k] |= uint64_t(_mm_movemask_ps(f[k]) & 1) << N;
        }
        marcas = 0u;
        for (uint32_t i = N - 3u; i <= N; ++i) // N >= 3: these four are all there is
            for (int k = 0; k < 6; ++k)
                marcas |= uint32_t(plano[k] >> i & 1u) << (6u * (N - i) + uint32_t(k));
        if (descarta || algum == 0u)
            return descarta ? Lote::Descartado : Lote::Desenhado;
        const auto tres = [](uint64_t v) { return v | v >> 1 | v >> 2; };
        const auto vertice = [this](uint32_t i) { return _mm_setr_ps(tx[i], ty[i], 0.0f, tw[i]); };
        for (uint64_t v = tres(longe & malha) & tres(perto & malha) & malha >> 2; v != 0u; v &= v - 1u)
        {
            const uint32_t i = uint32_t(std::countr_zero(v)); // the triangle i, i+1, i+2
            if (!MalhaL::cabe(D, vertice(i), vertice(i + 1u), vertice(i + 2u), uint32_t(sai[i]) << 12 | uint32_t(sai[i + 1u]) << 6 | sai[i + 2u], kCorte.folga))
                return Lote::Fora;
        }
        return Lote::Cortado;
    }

    // Without lights: the colour goes straight to its limits, and the normals stay out of the memory.
    static void semLuz(const float *D, uint32_t top, uint32_t N, uint32_t G, float *r, float *g, float *b, float *a)
    {
        const __m128 k = qw(D, 1019);
        for (uint32_t i = 0; i < G; i += 4)
        {
            __m128 cor[4];
            for (uint32_t j = 0; j < 4u; ++j)
                cor[j] = i + j < N ? vezes(_mm_cvtepi32_ps(_mm_loadu_si128(reinterpret_cast<const __m128i *>(D + 4u * (top + 5u * (i + j) + 2u)))), k) : zero();
            _MM_TRANSPOSE4_PS(cor[0], cor[1], cor[2], cor[3]);
            _mm_store_ps(r + i, cor[0]); _mm_store_ps(g + i, cor[1]); _mm_store_ps(b + i, cor[2]); _mm_store_ps(a + i, cor[3]);
        }
    }
    void deixaSemLuz(float *D, uint32_t top, uint32_t N) const
    {
        for (uint32_t i = 0; i < N; ++i)
        {
            float *const p = D + 4u * (top + 4u * i);
            const __m128 t = _mm_loadu_ps(D + 4u * (top + 5u * i + 1u));
            _mm_storeu_ps(p, pos[i]);
            _mm_storeu_ps(p + 4, i == 0u ? t : mais(hFin(t), zero()));
            _mm_storeu_ps(p + 8, _mm_setr_ps(cr[i], cg[i], cb[i], ca[i]));
        }
    }
    // After 0x15d0, in place of the positions.
    void deixaTestada(float *D, uint32_t top, uint32_t N) const
    {
        for (uint32_t i = 0; i < N; ++i)
            _mm_storeu_ps(D + 4u * (top + 4u * i), _mm_setr_ps(tx[i], ty[i], 0.0f, tw[i]));
    }

    // The fourth word of the texture coordinates, for even and for odd vertices (but for 0x15d0): what the skinning or the lights
    // had in the register, read ahead of the mesh. The L meshes read it as w of the vertex after their last one, and test it.
    __m128 quartas(const VU1State &s, const float *D, uint32_t top, uint32_t N, uint32_t G) const
    {
        const auto w = [&](uint32_t q) { return _mm_load_ss(D + 4u * (top + q) + 3u); };
        const auto limita = [](__m128 v) { return _mm_min_ss(hNorm(v), _mm_set_ss(255.0f)); };
        __m128 par, impar;
        if (comLuz && saida == Simples) { par = limita(w(4u * G + 14u)); impar = _mm_load_ss(D + 4u * 1019u + 3u); }
        else if (comLuz) { par = w(4u * G + 14u); impar = limita(w(4u * G + 2u)); }
        else if (saida == Simples) { par = w(5u * N); impar = _mm_set_ss(fimT); }
        else { par = _mm_cvtepi32_ps(_mm_castps_si128(w(5u * N + 2u))); impar = _mm_load_ss(&s.vf[16][3]); }
        const __m128 dois = _mm_unpacklo_ps(par, impar);
        return _mm_movelh_ps(dois, dois);
    }
    // The packet, in whole groups of four vertices, from the mesh that was left.
    template <Saida S> void escreve(const VU1State &s, const float *D, uint32_t top, uint32_t N, float *saida, __m128 quarta) const
    {
        const __m128 nevoa = qw(D, 1014), um = _mm_set1_ps(1.0f), k = S == Nevoa ? todos(nevoa, 2) : um, teto = _mm_set1_ps(255.0f), centro = mais(hFin(_mm_loadu_ps(s.vf[2])), zero());
        const Vetor x = abre(hFin(_mm_loadu_ps(s.vf[28]))), y = abre(hFin(_mm_loadu_ps(s.vf[29]))), z = abre(hFin(_mm_loadu_ps(s.vf[30]))), t = abre(hFin(_mm_loadu_ps(s.vf[31]))), c = abre(centro);
        const auto w = [&](int r) { return vezes(todos(hFin(_mm_loadu_ps(s.vf[r])), 3), k); };
        const __m128 xw = w(28), yw = w(29), zw = w(30), t3 = w(31), perto = vezes(todos(nevoa, 3), todos(nevoa, 2));
        const __m128 minimo = S == Nevoa ? perto : todos(centro, 3), maximo = mais(teto, perto), base = _mm_sub_ps(minimo, perto);
        const float *v = D + 4u * top;
        saida += 4;
        for (uint32_t i = 0; i < N; i += 4, v += 64, saida += 48)
        {
            __m128 X, Y, Z, W;
            if (S == Testada)
                X = _mm_load_ps(tx + i), Y = _mm_load_ps(ty + i), Z = t.z, W = _mm_load_ps(tw + i);
            else
            {
                const __m128 a = _mm_load_ps(px + i), b = _mm_load_ps(py + i), e = _mm_load_ps(pz + i);
                X = mais(mais(mais(t.x, vezes(x.x, a)), vezes(y.x, b)), vezes(z.x, e));
                Y = mais(mais(mais(t.y, vezes(x.y, a)), vezes(y.y, b)), vezes(z.y, e));
                Z = mais(t.z, vezes(z.z, e));
                W = mais(mais(mais(t3, vezes(xw, a)), vezes(yw, b)), vezes(zw, e));
            }
            const __m128 Q = hFin(_mm_div_ps(k, W));
            __m128 a = hFtoi(mais(c.x, vezes(X, Q)), 16.0f), b = hFtoi(mais(c.y, vezes(Y, Q)), 16.0f), e = hFtoi(mais(c.z, vezes(Z, Q)), 16.0f), d = zero();
            if (S == Nevoa)
                d = hFtoi(_mm_sub_ps(_mm_min_ps(_mm_max_ps(W, minimo), maximo), minimo), 16.0f);
            if (S == Testada)
                d = hFtoi(_mm_max_ps(_mm_min_ps(mais(base, vezes(W, todos(nevoa, 2))), teto), minimo), 16.0f);
            _MM_TRANSPOSE4_PS(a, b, e, d);
            const __m128 st01 = _mm_unpacklo_ps(_mm_loadu_ps(v + 4), _mm_loadu_ps(v + 20)), st23 = _mm_unpacklo_ps(_mm_loadu_ps(v + 36), _mm_loadu_ps(v + 52));
            __m128 f = vezes(hFin(_mm_movelh_ps(st01, st23)), Q), g = vezes(hFin(_mm_movehl_ps(st23, st01)), Q), h = Q, n = S == Testada ? _mm_movehl_ps(_mm_unpackhi_ps(_mm_loadu_ps(v + 36), _mm_loadu_ps(v + 52)), _mm_unpackhi_ps(_mm_loadu_ps(v + 4), _mm_loadu_ps(v + 20))) : quarta;
            _MM_TRANSPOSE4_PS(f, g, h, n);
            __m128 r0 = hFtoi(_mm_load_ps(cr + i), 1.0f), r1 = hFtoi(_mm_load_ps(cg + i), 1.0f), r2 = hFtoi(_mm_load_ps(cb + i), 1.0f), r3 = hFtoi(_mm_load_ps(ca + i), 1.0f);
            _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
            const auto poe = [&](float *p) {
                _mm_storeu_ps(p, f); _mm_storeu_ps(p + 4, r0); _mm_storeu_ps(p + 8, a); _mm_storeu_ps(p + 12, g); _mm_storeu_ps(p + 16, r1); _mm_storeu_ps(p + 20, b);
                _mm_storeu_ps(p + 24, h); _mm_storeu_ps(p + 28, r2); _mm_storeu_ps(p + 32, e); _mm_storeu_ps(p + 36, n); _mm_storeu_ps(p + 40, r3); _mm_storeu_ps(p + 44, d);
            };
            if (i + 4u <= N) { poe(saida); continue; }
            alignas(16) float sobra[48]; // never past the last vertex: the next buffer may start there
            poe(sobra);
            std::memcpy(saida, sobra, 48u * (N - i));
        }
    }

    // Triangle by triangle, after deixaTestada(): whole ones go on in the same strip, cut ones become a strip of their own.
    // As in MalhaL::corta(), but for the size of the packets; no triangle is dropped for the side it shows.
    // `z14`: what vf14.z has, for the scratch.
    template <class Entrega> uint64_t corta(const Corte &medidas, VU1State &s, float *D, uint32_t top, uint32_t N, uint64_t cy, uint32_t marcas, MalhaL::Resto z14, Entrega &&entrega) const
    {
        const __m128 c21 = qw(D, 1021), c22 = qw(D, 1022), nevoa = qw(D, 1014), um = _mm_set1_ps(1.0f), fk = todos(nevoa, 2), f0 = vezes(todos(nevoa, 3), fk), maximo = _mm_set1_ps(255.0f);
        const __m128 centro = mais(hFin(_mm_loadu_ps(s.vf[2])), zero()), minimo = todos(centro, 3), fundo = todos(mais(hFin(_mm_loadu_ps(s.vf[31])), zero()), 2);
        const __m128 k1 = _mm_setr_ps(hS(c21, 1), hS(c22, 1), hS(c22, 2), 1.0f), k0 = _mm_setr_ps(0.0f, 0.0f, hS(c21, 2), 0.0f);
        const auto vertice = [&](uint32_t i) { return _mm_setr_ps(tx[i], ty[i], 0.0f, tw[i]); };
        const auto textura = [&](uint32_t i) { return _mm_loadu_ps(D + 4u * (top + 4u * i + 1u)); };
        const auto cor = [&](uint32_t i) { return qw(D, top + 4u * i + 2u); };
        uint32_t livre = uint32_t(s.vi[14]) & 0xFFFFu, outro = uint32_t(s.vi[13]) & 0xFFFFu, n = 0;
        // `corte`: 0x8000 for a vertex that closes nothing; `meia`: the last word goes through a 16-bit register.
        const auto poe = [&](__m128 p, __m128 st, __m128 c, uint32_t corte, bool meia) {
            float *const q = D + 4u * (livre + 1u + 3u * n++);
            const __m128 W = todos(p, 3), Q = hFin(_mm_div_ps(um, W)), F = _mm_max_ps(_mm_min_ps(_mm_sub_ps(vezes(W, fk), f0), maximo), minimo);
            __m128i onde = _mm_castps_si128(hFtoi(_mm_blend_ps(mais(centro, vezes(_mm_blend_ps(p, fundo, 4), Q)), F, 8), 16.0f));
            if (meia) onde = _mm_or_si128(_mm_and_si128(onde, _mm_setr_epi32(-1, -1, -1, 0xFFFF)), _mm_setr_epi32(0, 0, 0, int(corte)));
            _mm_storeu_ps(q, _mm_blend_ps(vezes(_mm_blend_ps(hFin(st), um, 4), Q), st, 8));
            _mm_storeu_ps(q + 4, hFtoi(c, 1.0f));
            _mm_storeu_si128(reinterpret_cast<__m128i *>(q + 8), onde);
        };
        const __m128 longe = vezes(todos(nevoa, 3), _mm_sub_ps(zero(), fk));
        uint32_t t = 2, quinze = 3; // the triangle t-2, t-1, t; the vertex that it has read ahead
        for (bool acabou = false; !acabou;)
        {
            bool emTira = false, cheio = false;
            n = 0;
            cy += 16u;
            marcas = marcas << 18 | uint32_t(sai[t - 2u]) << 12 | uint32_t(sai[t - 1u]) << 6 | sai[t];
            // The scratch, as in MalhaL::corta().
            const uint32_t r = livre + medidas.rascunho;
            MalhaL::cantos(D, r);
            __m128 v0 = vertice(t - 2u), v1 = vertice(t - 1u), v2 = vertice(t); // z: only for the scratch
            do
            {
                bool nada = false;
                cy += 5u;
                MalhaL::grava(D, r + 1u, v2); MalhaL::grava(D, r + 3u, v0);
                __m128 resto10 = _mm_add_ss(longe, _mm_mul_ss(_mm_load_ss(tw + t - 2u), fk)); // vf10.w: the fog of the first vertex
                if ((marcas & 0x3FFFFu) == 0u)
                {
                    cy += emTira ? 15u : 35u;
                    s.vf[7][3] = hS(textura(t - 1u), 3);
                    if (!emTira)
                    {
                        poe(v0, textura(t - 2u), cor(t - 2u), 0x8000u, true);
                        poe(v1, textura(t - 1u), cor(t - 1u), 0x8000u, true);
                        v1 = _mm_blend_ps(v1, fundo, 4);
                        resto10 = hFtoi(_mm_max_ss(_mm_min_ss(resto10, maximo), minimo), 16.0f); // already converted
                    }
                    poe(v2, textura(t), cor(t), 0u, false);
                    v2 = _mm_blend_ps(v2, fundo, 4);
                    emTira = true;
                }
                else
                {
                    MalhaL::Ponto p[MalhaL::kPontos];
                    uint32_t m = 0;
                    p[0] = {v0, _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f)}; p[1] = {v1, _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f)}; p[2] = {v2, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f)};
                    uint32_t rascunho = r + 5u;
                    cy += MalhaL::planos(D, rascunho, z14, hS(fundo, 2), p, m, marcas) + (m == 0u ? 5u : 22u);
                    nada = m == 0u;
                    if (!nada) { resto10 = todos(cor(t - 1u), 3); s.vf[7][3] = hS(textura(t - 1u), 3); } // or the alpha of the second
                    const __m128 t0 = hFin(textura(t - 2u)), t1 = hFin(textura(t - 1u)), t2 = hFin(textura(t)), h0 = cor(t - 2u), h1 = cor(t - 1u), h2 = cor(t);
                    const auto mistura = [](const MalhaL::Ponto &g, __m128 a, __m128 b, __m128 c) { return mais(mais(vezes(a, todos(g.pesos, 1)), vezes(b, todos(g.pesos, 2))), vezes(c, todos(g.pesos, 3))); };
                    for (uint32_t k = 0; k < m; ++k) // first, last, second, last but one...
                    {
                        const MalhaL::Ponto &g = p[k & 1u ? m - 1u - (k >> 1) : k >> 1];
                        poe(g.pos, mistura(g, t0, t1, t2), mistura(g, h0, h1, h2), k < 2u ? 0x8000u : 0u, true);
                        cy += k & 1u ? k + 1u < m ? 19u : 15u : 11u;
                    }
                    emTira = false;
                }
                _mm_store_ss(&s.vf[10][3], resto10);
                ++t;
                v0 = nada ? v1 : mais(v1, zero()); v1 = mais(v2, zero()); v2 = mais(vertice(t), zero());
                cy += 2u;
                cheio = n >= medidas.cheio;
                acabou = t == N;
                marcas = marcas << 12 | uint32_t(sai[t - 2u]) << 6 | sai[t - 1u];
                quinze = cheio ? t : t + 1u;
                if (!cheio) // and the next vertex; after the last one, whatever is there
                {
                    marcas = marcas << 6 | (acabou ? MalhaL::lado(qw(D, top + 4u * N), k1, k0) : sai[t]);
                    cy += 2u;
                }
            } while (!cheio && !acabou);
            cy += 5u;
            if (n < 3u)
                break;
            const uint32_t fim = 0x8000u | n;
            std::memcpy(D + 4u * livre, &fim, 4);
            cy = entrega(cy + 4u, livre) + 4u + (acabou ? 2u : 0u);
            std::swap(livre, outro);
        }
        s.vi[13] = int32_t(outro); s.vi[14] = int32_t(livre);
        std::memcpy(&s.vf[15][3], D + 4u * (top + 4u * quinze) + 3u, 4);
        if (!z14.herdado) MalhaL::poeCatorze(s, &z14.z);
        s.clip = marcas & 0xFFFFFFu;
        return cy + 2u;
    }

    // Cycles up to the exit, and from there to the XGKICK (or to the end, when discarded, or to the first triangle, when cut).
    uint64_t ciclos(uint32_t N, Lote l) const
    {
        static constexpr uint8_t kExit[SaidaFim][2] = {{9, 19}, {11, 25}, {16, 35}};
        const uint32_t grupos = (N + 3u) / 4u;
        const uint64_t t = comLuz ? 68u + 30u * N + 10u * grupos + dasLuzes(N) : 43u + 30u * N;
        return l != Lote::Desenhado ? t + 22u + 7u * N : t + kExit[saida][0] * N + kExit[saida][1];
    }

    // ---- What is kept, for PS2X_VU_HLE_VERIFY ----
    static constexpr bool ficaVf(int r, int c) { return MalhaC::ficaVf(r, c); }
    static constexpr bool ficaVi(int r) { return MalhaC::ficaVi(r); }
    // All of the memory. `doLote`: what the lot wrote whole.
    static bool fica(const VU1State &s, uint32_t top, uint32_t N, Lote l, uint32_t q, uint32_t c, bool &doLote)
    {
        doLote = q >= top && q < top + 4u * N && (((q - top) & 3u) != 3u || c == 3u);
        for (const uint32_t b : {kTampao[1], kTampao[0]})
            if (const uint32_t o = q - b; q >= b && q < 696u)
            {
                if (l == Lote::Cortado)
                {
                    doLote = MalhaL::solta(q, c);
                    return !doLote;
                }
                doLote = l == Lote::Desenhado && b == (uint32_t(s.vi[13]) & 0xFFFFu) && o <= 3u * N;
                return !doLote || o != 4u || c != 3u || (uint32_t(s.vi[12]) & 0xFFFFu) != 0x1060u / 8u; // see MalhaT
            }
        return true;
    }

    // `entrega(cycles, q)`, `total` and what comes back: as in MalhaP.
    template <class Entrega> Lote desenha(VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint64_t &total, Entrega &&entrega)
    {
        float *const D = reinterpret_cast<float *>(mem);
        if (s.pc != 0u)
        {
            onde = hW(D, 1023, 1) & 0xFFFFu;
            return lote(s, D, top, N, false, total, entrega);
        }
        const VU1State antes = s;
        const uint32_t x = hW(D, 1023, 0);
        const uint64_t cy = preparo(x);
        onde = escolhe(x);
        prepara(s, D);
        const Lote l = lote(s, D, top, N, true, total, [&](uint64_t ciclo, uint32_t q) { return entrega(ciclo + cy, q) - cy; });
        if (total == 0u) s = antes;
        else total += cy;
        return l;
    }
    template <class Entrega> Lote lote(VU1State &s, float *D, uint32_t top, uint32_t N, bool inicio, uint64_t &total, Entrega &&entrega)
    {
        total = 0;
        if (!cobre(s, D, top, N) || !ossos(D, top, N))
            return Lote::Fora;
        const uint32_t G = (N + 3u) & ~3u, livre = uint32_t(s.vi[14]) & 0xFFFFu, outro = uint32_t(s.vi[13]) & 0xFFFFu;
        separa(D, top, N, G);
        const float z14 = hS(mais(qw(D, top + 5u * N + 1u), zero()), 2); // read by the skinning, one vertex ahead
        Lote l = Lote::Desenhado;
        uint32_t marcas = 0;
        if (saida == Testada && (l = testa(s, D, top, N, marcas)) == Lote::Fora)
            return l;
        if (inicio)
            hIs(D, 1023, 1, onde);
        if (comLuz)
        {
            ilumina(s, D, N, G);
            deixa(D, top, N, G);
        }
        else
        {
            semLuz(D, top, N, G, cr, cg, cb, ca);
            deixaSemLuz(D, top, N);
        }
        s.vi[12] = int32_t(onde);
        const uint64_t t = ciclos(N, l);
        if (comLuz) _mm_store_ss(&s.vf[10][3], _mm_sub_ss(zero(), hFin(_mm_load_ss(D + 4u * 979u + 3u))));
        const float z = comLuz ? D[4u * (top + 4u * G + 10u) + 2u] : z14;
        MalhaL::poeCatorze(s, saida != Testada ? D + 4u * (top + 4u * (N | 1u) + 2u) + 2u : &z);
        if (saida == Testada)
        {
            deixaTestada(D, top, N);
            MalhaL::etiqueta(D, outro); MalhaL::etiqueta(D, livre);
            s.clip = marcas;
            s.vf[15][3] = par15;
            if (l != Lote::Desenhado)
            {
                total = l == Lote::Descartado ? t : corta(kCorte, s, D, top, N, t, marcas, {z, false}, entrega);
                return l;
            }
        }
        if (saida == Testada) std::memcpy(&s.vf[7][3], D + 4u * (top + 4u * (N & ~1u) + 1u) + 3u, 4);
        const __m128 quarta = quartas(s, D, top, N, G); // before the packet: it may lie right after the mesh
        if (saida == Simples) s.vf[15][3] = 0.0f;
        else if (saida == Nevoa) _mm_store_ss(&s.vf[15][3], quarta);
        else
        {
            const __m128 nevoa = qw(D, 1014), k = todos(nevoa, 2);
            _mm_store_ss(&s.vf[15][3], mais(_mm_sub_ps(todos(mais(hFin(_mm_loadu_ps(s.vf[2])), zero()), 3), vezes(todos(nevoa, 3), k)), vezes(_mm_set1_ps(hS(qw(D, top + 4u * (N + (N & 1u))), 3)), k)));
        }
        etiqueta(D, livre, N, 1018u);
        float *const p = D + 4u * livre;
        if (saida == Simples) escreve<Simples>(s, D, top, N, p, quarta);
        else if (saida == Nevoa) escreve<Nevoa>(s, D, top, N, p, quarta);
        else escreve<Testada>(s, D, top, N, p, quarta);
        s.vi[13] = int32_t(livre); s.vi[14] = int32_t(outro);
        total = entrega(t, livre) + (saida == Testada ? 2u : 3u);
        return l;
    }
};

// The meshes of the second program of the characters (0x3c38) without lights, in plain C++. Skinned as in MalhaS. Two exits:
//   0x1060  without fog: no clip test, and the faces that show their back on the screen are not drawn
//   0x22c8  the one of MalhaL, instruction by instruction, on the skinned mesh: test, faces, fog and cut, with the buffers and
//           the scratch of MalhaS: a tag, 20 vertices or more, the weights at 63 and the polygons up to the bones (q696); a triangle
//           that needs more is refused. What MalhaL keeps is kept, in the same words, with vf14.z of the skinning in a cut lot that
//           writes no other; z of vf28..30 ends at 0
//
// INPUT, OUTPUT and WHAT IS KEPT of 0x1060: as the exit 0x1000 of MalhaS, but for the last word of each vertex: 0 in the first two, then
//   0x8000 (no-draw) or 0x7FE0. Not kept: the fourth word of the texture coordinates of the second vertex, vf16.w, which the
//   programs of this file do not keep. It is at q434 or q569, and of these programs only this one reads it back: with 43
//   vertices at TOP 215.
struct MalhaT : MalhaS
{
    static constexpr uint32_t kVoltaT = 0x3c38u, kFichaT = 0x198u / 8u, kSaidaT = 0x1060u / 8u, kSaidaR = 0x22c8u / 8u;
    static bool sua(uint32_t saida) { return saida == kSaidaT || saida == kSaidaR; }
    static bool sua(const VU1State &s, const float *D) { return sua(s.pc == 0u ? MalhaC::escolhe(kVariante[1], hW(D, 1023, 0)) : hW(D, 1023, 1) & 0xFFFFu); }
    MalhaL folha; // the lots of 0x22c8, once skinned

    // Lots that this code covers. Nothing is written before that.
    static Motivo cobre(const VU1State &s, const float *D, uint32_t top, uint32_t N)
    {
        const uint32_t a = uint32_t(s.vi[13]) & 0xFFFFu, b = uint32_t(s.vi[14]) & 0xFFFFu; // the two output buffers
        if (s.pc != kVoltaT || (uint32_t(s.vi[15]) & 0xFFFFu) != kFichaT)
            return Entrada;
        if (N < 3u || N > kMax || top + 5u * N > kTampao[0])
            return Vertices;
        const bool certo = ((a == kTampao[0] && b == kTampao[1]) || (a == kTampao[1] && b == kTampao[0])) && (hW(D, 1023, 2) & 0xFFFFu) == 0u && (hW(D, 980, 3) & 0xFFFFu) == 0u &&
                           (hW(D, 1020, 3) & 0x7FFFFFFFu) == 0u && hW(D, 1018, 1) >> 26 == 0xCu;
        return certo ? Tomado : Opcoes;
    }

    // The packet, from the mesh that was left.
    void escreveT(const VU1State &s, const float *D, uint32_t top, uint32_t N, float *saida, const float (&quarta)[4]) const
    {
        const __m128 um = _mm_set1_ps(1.0f);
        const Vetor x = abre(hFin(_mm_loadu_ps(s.vf[28]))), y = abre(hFin(_mm_loadu_ps(s.vf[29]))), z = abre(hFin(_mm_loadu_ps(s.vf[30]))), t = abre(hFin(_mm_loadu_ps(s.vf[31]))), c = abre(hFin(_mm_loadu_ps(s.vf[2]))); // -0 stays: it tells the side of a triangle with no area
        const auto w = [&](int r) { return todos(hFin(_mm_loadu_ps(s.vf[r])), 3); };
        const __m128 xw = w(28), yw = w(29), zw = w(30), tw = w(31);
        __m128 ultimoX = zero(), ultimoY = zero(), ax = zero(), ay = zero();
        const float *v = D + 4u * top;
        saida += 4;
        for (uint32_t i = 0; i < N; i += 4, v += 64, saida += 48)
        {
            const __m128 a = _mm_load_ps(px + i), b = _mm_load_ps(py + i), e = _mm_load_ps(pz + i);
            const __m128 W = mais(mais(mais(tw, vezes(xw, a)), vezes(yw, b)), vezes(zw, e)), Q = hFin(_mm_div_ps(um, W));
            const __m128 X = mais(c.x, vezes(mais(mais(mais(t.x, vezes(x.x, a)), vezes(y.x, b)), vezes(z.x, e)), Q)), Y = mais(c.y, vezes(mais(mais(mais(t.y, vezes(x.y, a)), vezes(y.y, b)), vezes(z.y, e)), Q));
            const __m128 Z = mais(c.z, vezes(mais(t.z, vezes(z.z, e)), Q));
            // The triangle that vertex i closes: the edges as the original takes them, odd vertices from the newest one.
            const auto antes = [](__m128 agora, __m128 ultimo) { return _mm_castsi128_ps(_mm_alignr_epi8(_mm_castps_si128(agora), _mm_castps_si128(ultimo), 12)); };
            const auto lado = [](__m128 agora, __m128 era) { return _mm_sub_ps(_mm_blend_ps(era, agora, 10), _mm_blend_ps(agora, era, 10)); };
            const __m128 dx = lado(X, antes(X, ultimoX)), dy = lado(Y, antes(Y, ultimoY)), ex = antes(dx, ax), ey = antes(dy, ay);
            const __m128 gx = _mm_blend_ps(ex, dx, 10), gy = _mm_blend_ps(ey, dy, 10), hx = _mm_blend_ps(dx, ex, 10), hy = _mm_blend_ps(dy, ey, 10);
            const __m128i costas = _mm_srai_epi32(_mm_castps_si128(_mm_sub_ps(vezes(gx, hy), vezes(hx, gy))), 31);
            ultimoX = X; ultimoY = Y; ax = dx; ay = dy;
            __m128i marca = _mm_blendv_epi8(_mm_set1_epi32(0x7FE0), _mm_set1_epi32(int(0xFFFF8000u)), costas);
            if (i == 0u) marca = _mm_blend_epi16(marca, _mm_setzero_si128(), 15);
            __m128 f0 = hFtoi(X, 16.0f), f1 = hFtoi(Y, 16.0f), f2 = hFtoi(Z, 16.0f), f3 = _mm_castsi128_ps(marca);
            _MM_TRANSPOSE4_PS(f0, f1, f2, f3);
            const __m128 onde[4] = {f0, f1, f2, f3};
            for (uint32_t j = 0; j < 4u && i + j < N; ++j)
            {
                float *const q = saida + 12u * j;
                _mm_storeu_ps(q, _mm_blend_ps(vezes(_mm_blend_ps(hFin(_mm_loadu_ps(v + 16u * j + 4u)), um, 4), _mm_set1_ps(hS(Q, int(j)))), _mm_load1_ps(quarta + (i + j < 2u ? j : 2u + (j & 1u))), 8));
                _mm_storeu_ps(q + 4, hFtoi(_mm_loadu_ps(v + 16u * j + 8u), 1.0f));
                _mm_storeu_ps(q + 8, onde[j]);
            }
        }
    }
    static uint64_t ciclosT(uint32_t N) { return 42u * N + 59u; }

    // The exit 0x22c8, after separa() and semLuz(). `z`: what the skinning leaves in vf14.z.
    template <class Kick> Motivo recorta(VU1State &s, float *D, uint32_t top, uint32_t N, float z, uint64_t &ciclo, Lote &l, Kick &&kick)
    {
        const uint32_t M = N + (N & 1u); // in pairs, as in MalhaL: with an odd N, what is in memory after the mesh
        if (M != N)
        {
            const __m128 p = qw(D, top + 4u * N);
            px[N] = hS(p, 0); py[N] = hS(p, 1); pz[N] = hS(p, 2);
        }
        if ((M & 2u) != 0u) // the last group of four: the last two again
            for (uint32_t i = M; i < M + 2u; ++i) { px[i] = px[i - 2u]; py[i] = py[i - 2u]; pz[i] = pz[i - 2u]; }
        l = folha.transforma(s, D, M, [this](uint32_t i, __m128 &a, __m128 &b, __m128 &c) { a = _mm_load_ps(px + i); b = _mm_load_ps(py + i); c = _mm_load_ps(pz + i); });
        if (l == Lote::Cortado && folha.cruzam(D, N, kTeto, kCorte.folga) > kTeto) // the bones follow the second buffer
            return Orcamento;
        if (primeira)
            hIs(D, 1023, 1, onde);
        deixaSemLuz(D, top, N);
        MalhaL::poeCatorze(s, &z);
        ciclo += folha.template aceito<true>(l, kCorte, s, D, top, N, ciclosR(N), [&](uint64_t t, uint32_t q) { return kick(ciclo + t, q) - ciclo; });
        if (l == Lote::Desenhado)
        {
            const float cor = hS(hFtoi(qw(D, top + 4u * ((N & ~1u) - 1u) + 2u), 1.0f), 2);
            MalhaL::poeCatorze(s, &cor);
        }
        for (int r = 28; r < 31; ++r) s.vf[r][2] = 0.0f; // had w there for a while
        s.vi[12] = int32_t(kSaidaR);
        return Tomado;
    }
    static constexpr uint32_t kTeto = 60000u; // of cycles of the triangles
    // What the lot takes more than one of MalhaL.
    static uint64_t ciclosR(uint32_t N) { return 30u * N + 23u * ((N + 1u) / 2u) + 64u - MalhaL::ciclos(Lote::Descartado, N); }

    // `kick`, `ciclo` and what comes back: as in MalhaC.
    template <class Kick> Motivo desenha(VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint64_t &ciclo, Lote &l, Kick &&kick)
    {
        float *const D = reinterpret_cast<float *>(mem);
        return comeca(kVariante[1], s, D, ciclo, [&] { return lote(s, D, top, N, ciclo, l, kick); });
    }
    template <class Kick> Motivo lote(VU1State &s, float *D, uint32_t top, uint32_t N, uint64_t &ciclo, Lote &l, Kick &&kick)
    {
        if (const Motivo m = cobre(s, D, top, N); m != Tomado)
            return m;
        if (!ossos(D, top, N))
            return Opcoes;
        const uint32_t G = (N + 3u) & ~3u, livre = uint32_t(s.vi[14]) & 0xFFFFu, outro = uint32_t(s.vi[13]) & 0xFFFFu;
        separa(D, top, N, G);
        const float adiante = hS(mais(qw(D, top + 5u * N + 1u), zero()), 2); // read by the skinning, one vertex ahead
        semLuz(D, top, N, G, cr, cg, cb, ca);
        if (onde == kSaidaR)
            return recorta(s, D, top, N, adiante, ciclo, l, kick);
        if (primeira)
            hIs(D, 1023, 1, onde);
        deixaSemLuz(D, top, N);
        const float z = N > 3u ? hS(hFtoi(qw(D, top + 4u * ((N & ~1u) - 1u) + 2u), 1.0f), 2) : adiante; // the last colour of an odd vertex
        MalhaL::poeCatorze(s, &z);
        // The fourth word of the texture coordinates: the first vertex, the second, the even and the odd ones. See MalhaS::quartas().
        const float *const fim = D + 4u * (top + 5u * N);
        float quarta[4];
        _mm_store_ss(&quarta[0], _mm_cvtepi32_ps(_mm_castps_si128(_mm_load_ss(fim + 11u))));
        std::memcpy(&quarta[1], &s.vf[16][3], 4); std::memcpy(&quarta[2], fim + 7u, 4); std::memcpy(&quarta[3], fim + 19u, 4);
        etiqueta(D, livre, N, 1018u);
        escreveT(s, D, top, N, D + 4u * livre, quarta);
        std::memcpy(&s.vf[15][3], D + 4u * (livre + 3u + 3u * ((N - 1u) & ~1u)) + 3u, 4);
        s.vi[12] = int32_t(kSaidaT); s.vi[13] = int32_t(livre); s.vi[14] = int32_t(outro);
        ciclo = kick(ciclo + ciclosT(N), livre) + kDepois;
        return Tomado;
    }
};

// The characters whose mesh may cross the edge of the screen (the first program, 0x3a68, with 1023.x = 10 or 11: the exit 0x23e8), in
// plain C++. Skinned and lit as in MalhaC; then the test against the screen volume and the triangles that face away, as in MalhaL, and
// the two packets of MalhaC. A mesh inside the volume goes out as it is, in two parts when it has more than 18 vertices; one that is cut
// goes through a strip at q588, sent out at 16 vertices or more.
//
// INPUT
//   as in MalhaC, with q1021/q1022 the screen volume
// OUTPUT
//   PACKED packets, as in MalhaC, but for the fog word: the bit of a triangle that is left out is added to the fog; none if the
//   mesh is outside one plane, or if nothing of it is left
// WHAT IS KEPT
//   what MalhaC keeps, with the clip-space positions over the mesh, two at a time, and what each vertex adds to the fog in their z
//   the clip flags: the last four vertices that the test or the cut looked at
//   the strip at q588 and the scratch of the cut in the buffers, as in MalhaF, but for x of the weights: see MalhaL::solta()
//   vf7.w, vf10.w, vf14.z and vf15.w; z of vf28..30 ends at 0
// WHAT IS NOT KEPT (other registers, flags) keeps the value it had before the lot.
struct MalhaR : MalhaT
{
    static constexpr uint32_t kSaidaC = 0x23e8u / 8u, kTampaoR[3] = {360u, 436u, 512u}, kTira = 588u, kCabem = 18u, kCheio = 16u;
    static constexpr uint32_t kFolga = kTira - kTampaoR[2] - 6u; // for the polygons of a triangle, before the strip
    static constexpr float kFora = 4196352.0f; // the no-draw bit, once in 12.4 fixed point, and one that nobody reads
    static bool sua(const VU1State &s, const float *D) { return s.pc == 0u ? (hW(D, 1023, 0) & 14u) == 10u : (hW(D, 1023, 1) & 0xFFFFu) == kSaidaC; }

    // Lots that this code covers. Nothing is written before that.
    Motivo cobre(const Variante &v, const VU1State &s, const float *D, uint32_t top, uint32_t N)
    {
        const auto vi = [&s](uint32_t r) { return uint32_t(s.vi[r]) & 0xFFFFu; };
        const auto negativo0 = [&s](int c) { const uint32_t b = MalhaL::bits(s.vf[c][3]); return b >> 31 && !(b & 0x7F800000u); }; // -0: z and w would differ
        if (s.pc != v.volta || vi(15) != v.ficha)
            return Entrada;
        if (N < 3u || N > v.maximo || top + 5u * N > kTampaoR[0] || top + 4u * N + 12u > kTampaoR[0]) // it reads ahead of the mesh
            return Vertices;
        uint32_t vistos = 0;
        for (uint32_t k = 0; k < 3u; ++k)
            for (uint32_t b = 0; b < 3u; ++b)
                vistos |= uint32_t(vi(12u + k) == kTampaoR[b]) << b;
        if (vistos != 7u || (hW(D, 1023, 2) & 0xFFFFu) != 0u || (hW(D, 1020, 3) & 0x7FFFFFFFu) != 0u || hW(D, 1018, 1) >> 26 != 0xCu || hW(D, 962, 1) >> 26 != 0xCu ||
            hTamanho(D, 956) != 3u || hTamanho(D, 959) > 3u || (hW(D, 980, 3) & 0xFFFFu) == 0u || negativo0(28) || negativo0(29) || negativo0(30))
            return Opcoes;
        return lista(D) ? Tomado : Opcoes;
    }

    // Cycles: 0..2 the setup in a first run, the test, and each pair of it; 3 what is left when nothing is drawn, or before the first
    // strip; 4, 5 one part or two; 6 between the parts; 7, 8 a packet and each of its pairs; 9 after the last; 10 a strip begins; 11 a
    // triangle that faces away; 12, 13 one that is inside, first of a strip or not; 14 one that the planes leave nothing of; 15, 16 a
    // polygon and each of its vertices; 17 a strip is sent; 18, 19 after the last strip and after another; 20 nothing left to send.
    static constexpr uint32_t kC[21] = {21u, 68u, 23u, 21u, 26u, 26u, 10u, 19u, 19u, 7u, 23u, 11u, 39u, 23u, 14u, 30u, 9u, 7u, 10u, 5u, 5u};
    static uint32_t custo(int qual, uint32_t vezes = 1u) { return kC[qual] * vezes; }

    // The vertex after a strip with an odd number of them, as in MalhaF: converted, not sent, and made of what was left at q588. Its
    // words that come from one that is not kept are not kept either. By buffer and vertex, a bit for each of its twelve words.
    static inline thread_local uint16_t sobra[3][32] = {};
    static uint32_t qual(uint32_t tampao) { return tampao == kTampaoR[0] ? 0u : tampao == kTampaoR[1] ? 1u : 2u; }
    static bool alheia(uint32_t tampao, uint32_t o, uint32_t c) { return o != 0u && o < 97u && (sobra[qual(tampao)][(o - 1u) / 3u] >> (4u * ((o - 1u) % 3u) + c) & 1u) != 0u; }
    [[gnu::noinline, gnu::cold]] static void anotaPacotes(uint32_t c, uint32_t a, uint32_t base, uint32_t n, uint32_t M)
    {
        for (const uint32_t t : {a, c}) std::memset(sobra[qual(t)], 0, 2u * (t == a ? n : M));
        MalhaL::limpa(c, 3u * M + 1u); MalhaL::limpa(a, 3u * n + 1u);
        if (n == M) return;
        MalhaL::limpa(a + 3u * n + 3u, 1u);
        const uint32_t q = base + 4u * n;
        const uint32_t onde = (MalhaL::solta(q, 0u) ? 0x100u : 0u) | (MalhaL::solta(q, 2u) ? 0x800u : 0u);
        sobra[qual(c)][n] = uint16_t(onde | (MalhaL::solta(q + 1u, 0u) ? 1u : 0u) | (MalhaL::solta(q + 2u, 0u) ? 0x10u : 0u) | (MalhaL::solta(q + 2u, 2u) ? 0x40u : 0u));
        sobra[qual(a)][n] = uint16_t((sobra[qual(a)][n] & 0xFFu) | onde);
    }

    // The two packets of `n` vertices from qword `base`, already in clip space, with what goes to the fog in z. In pairs: with an odd `n`,
    // one vertex more, that is not sent. `quarta`: the fourth word of the texture coordinates of even and odd ones. Rotates the buffers.
    template <class Kick> static uint64_t leva(VU1State &s, float *D, uint32_t base, uint32_t n, const float (&quarta)[2], uint64_t t, Kick &&kick)
    {
        const uint32_t a = uint32_t(s.vi[12]) & 0xFFFFu, b = uint32_t(s.vi[13]) & 0xFFFFu, c = uint32_t(s.vi[14]) & 0xFFFFu, M = n + (n & 1u);
        const __m128 nevoa = qw(D, 1014), k = todos(nevoa, 2), um = _mm_set1_ps(1.0f), teto = _mm_set1_ps(255.0f), cru = hFin(_mm_loadu_ps(s.vf[2])), centro = mais(cru, zero());
        const __m128 minimo = todos(cru, 3), menos = _mm_sub_ps(todos(centro, 3), vezes(todos(nevoa, 3), k)), fundo = mais(zero(), todos(hFin(_mm_loadu_ps(s.vf[31])), 2));
        const __m128 ox = todos(centro, 0), oy = todos(centro, 1), oz = todos(centro, 2), quartas = _mm_setr_ps(quarta[0], quarta[1], quarta[0], quarta[1]);
        const Vetor bx = abre(qw(D, 963)), by = abre(qw(D, 964)), bz = abre(qw(D, 965));
        const __m128 desloca = qw(D, 966), realce = todos(qw(D, 965), 3), gx = _mm_sub_ps(zero(), todos(desloca, 2)), gy = _mm_sub_ps(zero(), todos(desloca, 3)), dx = todos(desloca, 0), dy = todos(desloca, 1);
        if (MalhaL::anotando) anotaPacotes(c, a, base, n, M);
        MalhaC::etiqueta(D, c, n, 1018u);
        MalhaC::etiqueta(D, a, n, 962u);
        const float *v = D + 4u * base;
        float *p = D + 4u * c + 4u, *o = D + 4u * a + 4u;
        for (uint32_t i = 0; i < M; i += 4, v += 64, p += 48, o += 48)
        {
            __m128 X = _mm_loadu_ps(v), Y = _mm_loadu_ps(v + 16), Z = _mm_loadu_ps(v + 32), W = _mm_loadu_ps(v + 48);
            _MM_TRANSPOSE4_PS(X, Y, Z, W);
            W = hFin(W);
            const __m128 Q = hFin(_mm_div_ps(um, W));
            const __m128 F = mais(_mm_max_ps(_mm_min_ps(mais(menos, vezes(W, k)), teto), minimo), hFin(Z));
            __m128 x = hFtoi(mais(ox, vezes(hFin(X), Q)), 16.0f), y = hFtoi(mais(oy, vezes(hFin(Y), Q)), 16.0f), z = hFtoi(mais(oz, vezes(fundo, Q)), 16.0f), f = hFtoi(F, 16.0f);
            _MM_TRANSPOSE4_PS(x, y, z, f);
            const __m128 onde[4] = {x, y, z, f};
            const __m128 st01 = _mm_unpacklo_ps(_mm_loadu_ps(v + 4), _mm_loadu_ps(v + 20)), st23 = _mm_unpacklo_ps(_mm_loadu_ps(v + 36), _mm_loadu_ps(v + 52));
            __m128 e = vezes(hFin(_mm_movelh_ps(st01, st23)), Q), g = vezes(hFin(_mm_movehl_ps(st23, st01)), Q), h = Q, j = quartas;
            _MM_TRANSPOSE4_PS(e, g, h, j);
            const __m128 st[4] = {e, g, h, j};
            __m128 NX = hFin(_mm_loadu_ps(v + 12)), NY = hFin(_mm_loadu_ps(v + 28)), NZ = hFin(_mm_loadu_ps(v + 44)), NW = hFin(_mm_loadu_ps(v + 60));
            _MM_TRANSPOSE4_PS(NX, NY, NZ, NW);
            e = vezes(_mm_sub_ps(mais(mais(vezes(bx.x, NX), vezes(by.x, NY)), vezes(bz.x, NZ)), dx), vezes(gx, Q));
            g = vezes(_mm_sub_ps(mais(mais(vezes(bx.y, NX), vezes(by.y, NY)), vezes(bz.y, NZ)), dy), vezes(gy, Q));
            h = Q; j = quartas;
            _MM_TRANSPOSE4_PS(e, g, h, j);
            const __m128 outro[4] = {e, g, h, j};
            for (uint32_t l = 0; l < 4u && i + l < M; ++l)
            {
                const __m128 cor = hFin(_mm_loadu_ps(v + 16u * l + 8u));
                float *const r = p + 12u * l, *const w = o + 12u * l;
                _mm_storeu_ps(r, st[l]); _mm_storeu_ps(r + 4, hFtoi(cor, 1.0f)); _mm_storeu_ps(r + 8, onde[l]);
                _mm_storeu_ps(w + 8, onde[l]);
                if (i + l == n) break;
                _mm_storeu_ps(w, outro[l]);
                _mm_storeu_ps(w + 4, hFtoi(_mm_blend_ps(_mm_min_ps(vezes(cor, realce), teto), cor, 8), 1.0f));
            }
        }
        // Read ahead: the texture coordinates, and the alpha of the vertex after the last one, or of the last one, already converted.
        std::memcpy(&s.vf[7][3], D + 4u * (base + 4u * M + 1u) + 3u, 4);
        const float *const alfa = D + 4u * (base + 4u * (n - (n & 1u)) + 2u) + 3u;
        if (n & 1u) _mm_store_ss(&s.vf[15][3], hFtoi(hFin(_mm_load_ss(alfa)), 1.0f));
        else std::memcpy(&s.vf[15][3], alfa, 4);
        t = kick(t + custo(7) + custo(8, M / 2u), 959u);
        t = kick(t + kEntre, c);
        t = kick(t + brilho(n), 956u);
        t = kick(t + kEntre, a);
        s.vi[12] = int32_t(c); s.vi[13] = int32_t(a); s.vi[14] = int32_t(b);
        return t;
    }

    // Triangle by triangle, into the strip, as MalhaF::cortaDupla(); the ones that face away are left out before the planes.
    template <class Kick> uint64_t cortaTira(VU1State &s, float *D, uint32_t top, uint32_t N, float (&quarta)[2], uint64_t t, Kick &&kick)
    {
        const __m128 c21 = qw(D, 1021), c22 = qw(D, 1022), k1 = _mm_setr_ps(hS(c21, 1), hS(c22, 1), hS(c22, 2), 1.0f), k0 = _mm_setr_ps(0.0f, 0.0f, hS(c21, 2), 0.0f), corte = _mm_set1_ps(2048.0f);
        const auto vertice = [&](uint32_t i) { return _mm_blend_ps(_mm_loadu_ps(D + 4u * (top + 4u * i)), zero(), 4); };
        const auto dado = [&](uint32_t i, uint32_t q) { return _mm_loadu_ps(D + 4u * (top + 4u * i + q)); };
        uint32_t i = 2, n = 0, marcas = 0;
        const auto poe = [&](__m128 p, __m128 st, __m128 cor, __m128 normal) {
            float *const q = D + 4u * (kTira + 4u * n++);
            _mm_storeu_ps(q, p); _mm_storeu_ps(q + 4, st); _mm_storeu_ps(q + 8, cor); _mm_storeu_ps(q + 12, normal);
            if (MalhaL::anotando) MalhaL::limpa(kTira + 4u * (n - 1u), 4u);
        };
        MalhaL::Resto z14{s.vf[14][2], false};
        for (bool acabou = false; !acabou;)
        {
            bool emTira = false, cheio = false;
            n = 0;
            t += custo(10);
            marcas = uint32_t(folha.sai[i - 2u]) << 12 | uint32_t(folha.sai[i - 1u]) << 6 | folha.sai[i];
            const uint32_t r = (uint32_t(s.vi[14]) & 0xFFFFu) + 1u;
            MalhaL::cantos(D, r);
            __m128 v0 = vertice(i - 2u), v1 = vertice(i - 1u), v2 = vertice(i);
            do // the triangle i-2, i-1, i
            {
                MalhaL::grava(D, r + 1u, v2); MalhaL::grava(D, r + 3u, v0);
                if (folha.corte[i] != 0.0f)
                {
                    t += custo(11);
                    emTira = false;
                }
                else if ((marcas & 0x3FFFFu) == 0u)
                {
                    t += emTira ? custo(13) : custo(12);
                    if (!emTira)
                    {
                        poe(_mm_blend_ps(v0, corte, 4), dado(i - 2u, 1), dado(i - 2u, 2), dado(i - 2u, 3));
                        poe(_mm_blend_ps(v1, corte, 4), dado(i - 1u, 1), dado(i - 1u, 2), dado(i - 1u, 3));
                    }
                    poe(v2, dado(i, 1), dado(i, 2), dado(i, 3));
                    emTira = true;
                }
                else
                {
                    MalhaL::Ponto p[MalhaL::kPontos];
                    uint32_t m = 0;
                    p[0] = {v0, _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f)}; p[1] = {v1, _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f)}; p[2] = {v2, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f)};
                    uint32_t rascunho = r + 5u;
                    t += MalhaL::planos<true, MalhaL::TiraC>(D, rascunho, z14, 0.0f, p, m, marcas) + (m == 0u ? custo(14) : custo(15) + custo(16, m) - (m & 1u));
                    if (m != 0u)
                    {
                        const auto mistura = [&](const MalhaL::Ponto &g, uint32_t q) { return mais(mais(vezes(hFin(dado(i - 2u, q)), todos(g.pesos, 1)), vezes(hFin(dado(i - 1u, q)), todos(g.pesos, 2))), vezes(hFin(dado(i, q)), todos(g.pesos, 3))); };
                        for (uint32_t j = 0; j < m; ++j) // first, last, second, last but one...
                        {
                            const MalhaL::Ponto &g = p[j & 1u ? m - 1u - (j >> 1) : j >> 1];
                            poe(j < 2u ? _mm_blend_ps(g.pos, corte, 4) : g.pos, mistura(g, 1), mistura(g, 2), mistura(g, 3));
                        }
                        quarta[0] = hS(dado(i - 2u, 2), 3); quarta[1] = hS(dado(i - 1u, 2), 3);
                        z14 = {hS(dado(i, 3), 2), false};
                    }
                    emTira = false;
                }
                ++i;
                v0 = mais(v1, zero()); v1 = mais(v2, zero()); v2 = mais(vertice(i), zero());
                cheio = n >= kCheio;
                acabou = i == N;
                marcas = marcas << 18 | uint32_t(folha.sai[i - 2u]) << 12 | uint32_t(folha.sai[i - 1u]) << 6 | (acabou ? MalhaL::lado(qw(D, top + 4u * N), k1, k0) : folha.sai[i]);
            } while (!cheio && !acabou);
            std::memcpy(&s.vf[15][3], D + 4u * (top + 4u * (i + 1u)) + 3u, 4);
            if (cheio) t -= 2u; // it does not get to the count of the triangles
            if (n < 3u) { t += custo(20); break; }
            t += custo(17);
            t = leva(s, D, kTira, n, quarta, t, kick) + (acabou ? custo(18) : custo(19));
        }
        s.clip = marcas & 0xFFFFFFu;
        s.vf[10][3] = quarta[1];
        MalhaL::poeCatorze(s, &z14.z);
        return t;
    }

    // `kick`, `ciclo` and what comes back: as in MalhaC.
    template <class Kick> Motivo desenha(const Variante &v, VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint32_t maximo, uint64_t &ciclo, Lote &l, Kick &&kick)
    {
        float *const D = reinterpret_cast<float *>(mem);
        if (s.pc != 0u)
            return lote(v, s, D, top, N, false, maximo, ciclo, l, kick);
        const VU1State antes = s;
        MalhaC::prepara(v, s, D, 0u);
        for (uint32_t k = 0; k < 3u; ++k) s.vi[12u + k] = int32_t(kTampaoR[k]);
        const Motivo m = lote(v, s, D, top, N, true, maximo, ciclo, l, kick);
        if (m != Tomado) s = antes;
        return m;
    }
    template <class Kick> Motivo lote(const Variante &v, VU1State &s, float *D, uint32_t top, uint32_t N, bool inicio, uint32_t maximo, uint64_t &ciclo, Lote &l, Kick &&kick)
    {
        if (const Motivo m = cobre(v, s, D, top, N); m != Tomado)
            return m;
        if (!ossos(D, top, N))
            return Opcoes;
        const uint32_t G = (N + 3u) & ~3u, M = N + (N & 1u);
        separa(D, top, N, G);
        if (M != N) // it tests in pairs: what is in memory after the mesh
        {
            const __m128 p = qw(D, top + 4u * N);
            px[N] = hS(p, 0); py[N] = hS(p, 1); pz[N] = hS(p, 2);
        }
        if ((M & 2u) != 0u) // the last group of four: the last two again
            for (uint32_t i = M; i < M + 2u; ++i) { px[i] = px[i - 2u]; py[i] = py[i - 2u]; pz[i] = pz[i - 2u]; }
        l = folha.transforma(s, D, M, [this](uint32_t i, __m128 &a, __m128 &b, __m128 &c) { a = _mm_load_ps(px + i); b = _mm_load_ps(py + i); c = _mm_load_ps(pz + i); });
        uint64_t t = (inicio ? custo(0) : 0u) + custo(1) + custo(2, M / 2u) + 30u * N + 10u * (G / 4u) + dasLuzes(N);
        if (const uint32_t resto = uint32_t(t) + 200u * N; l == Lote::Cortado && folha.cruzam(D, N, maximo - resto, kFolga) > maximo - resto) // with what the packets take
            return Orcamento;
        if (inicio)
            hIs(D, 1023, 1, kSaidaC);
        ilumina(s, D, N, G);
        deixa(D, top, N, G);
        MalhaL::poeCatorze(s, D + 4u * (top + 4u * G + 10u) + 2u);
        _mm_store_ss(&s.vf[10][3], _mm_sub_ss(zero(), hFin(_mm_load_ss(D + 4u * 979u + 3u))));
        folha.faces(M);
        for (uint32_t i = 0; i < M; ++i)
            _mm_storeu_ps(D + 4u * (top + 4u * i), _mm_setr_ps(folha.x[i], folha.y[i], folha.corte[i] != 0.0f ? kFora : 0.0f, folha.w[i]));
        s.clip = folha.recorte(D, M);
        float quarta[2] = {D[4u * 977u + 3u], s.vf[10][3]};
        if (l == Lote::Descartado)
        {
            MalhaL::resto(s, D, top, N, false);
            t += custo(3);
        }
        else if (l == Lote::Cortado)
            t = cortaTira(s, D, top, N, quarta, ciclo + t + custo(3), kick) - ciclo;
        else if (N <= kCabem)
            t = leva(s, D, top, N, quarta, ciclo + t + custo(4), kick) + custo(9) - ciclo;
        else
        {
            t = leva(s, D, top, kCabem, quarta, ciclo + t + custo(5), kick) + custo(6);
            t = leva(s, D, top + 4u * (kCabem - 2u), N - (kCabem - 2u), quarta, t, kick) + custo(9) - ciclo;
        }
        for (int r = 28; r < 31; ++r) s.vf[r][2] = 0.0f;
        ciclo += t;
        return Tomado;
    }

    // ---- What is kept, for PS2X_VU_HLE_VERIFY ----
    static bool sua(const VU1State &s) { const auto dela = [&s](int r) { const uint32_t b = uint32_t(s.vi[r]) & 0xFFFFu; return b == kTampaoR[1] || b == kTampaoR[2]; }; return dela(13) || dela(14); }
    static bool fica(const VU1State &s, uint32_t top, uint32_t N, Lote l, uint32_t q, uint32_t c, bool &doLote)
    {
        const uint32_t R = N > kCabem ? N - (kCabem - 2u) : N;
        const auto ate = [&](int r, uint32_t M) { const uint32_t b = uint32_t(s.vi[r]) & 0xFFFFu; return q >= b && q <= b + 3u * M; };
        doLote = (q >= top && q < top + 4u * N) || (l == Lote::Desenhado && (ate(12, R) || ate(13, R)));
        if (l != Lote::Descartado)
            for (const uint32_t b : kTampaoR)
                if (q >= b && q < b + 76u && (MalhaL::solta(q, c) || alheia(b, q - b, c)))
                    return !(doLote = true);
        return true;
    }
};

// The characters without perspective (the programs that wait at 0x3138 and 0x2ce0, 1023.x = 8), in plain C++. Skinned and lit as in
// MalhaC; the matrix goes straight to pixels, and nothing is divided. The first program leaves out the triangles that face
// the way that q1023.z says; the second one draws them all.
//
// INPUT
//   as in MalhaC, without the highlight; q1008..1011 are only read by a first run, with their z
// OUTPUT
//   one PACKED packet: tag, then (s, t, 1), colour, (x, y, z, fog | no-draw bit) per vertex
// WHAT IS KEPT
//   what MalhaC keeps, and vf14.z: the last edge that the first program took, or the colour after the lights
// WHAT IS NOT KEPT (other registers, flags) keeps the value it had before the lot.
struct MalhaA : MalhaS
{
    struct Variante
    {
        uint32_t volta, ficha, saida; // pc of the entry, what vi15 holds there, q1023.y
        bool faces;                   // culls
        uint8_t desenho[2];           // cycles of the exit: per vertex, and the rest
        uint8_t preparo;              // cycles of a first run
    };
    static constexpr Variante kVariante[2] = {{0x3138u, 0x128u / 8u, 0xff0u / 8u, true, {12, 19}, 18}, {0x2ce0u, 0x110u / 8u, 0xfd8u / 8u, false, {8, 23}, 15}};

    // The first run of a mesh: the setup. Pixels of the screen, half of one to the left and up.
    static void prepara(const Variante &v, VU1State &s, const float *D)
    {
        const __m128 pixel = hFinQ(D, 1015u);
        for (uint32_t c = 0; c < 4u; ++c)
        {
            __m128 x = hFinQ(D, 1008u + c);
            if (c == 3u) x = _mm_sub_ps(x, _mm_setr_ps(0.5f, 0.5f, 0.0f, 0.0f));
            _mm_storeu_ps(s.vf[28u + c], vezes(x, pixel));
            std::memcpy(&s.vf[28u + c][3], D + 4u * (1008u + c) + 3u, 4);
        }
        std::memcpy(s.vf[2], D + 4u * 1016u, 12);
        _mm_storel_pi(reinterpret_cast<__m64 *>(s.vf[2]), mais(hFinQ(D, 1016u), hFinQ(D, 1017u)));
        s.vf[2][3] = 0.0f;
        s.vi[12] = int32_t(v.saida); s.vi[13] = int32_t(kTampao[0]); s.vi[14] = int32_t(kTampao[1]); s.vi[15] = int32_t(v.ficha);
        s.pc = v.volta;
    }
    // Lots that this code covers. Nothing is written before that.
    Motivo cobre(const Variante &v, const VU1State &s, const float *D, uint32_t top, uint32_t N)
    {
        const uint32_t a = uint32_t(s.vi[13]) & 0xFFFFu, b = uint32_t(s.vi[14]) & 0xFFFFu; // the two output buffers
        if (s.pc != v.volta || (uint32_t(s.vi[15]) & 0xFFFFu) != v.ficha)
            return Entrada;
        if (N < 3u || N > kMax || top + 5u * N > kTampao[0] || top + 4u * ((N + 3u) & ~3u) > kTampao[0])
            return Vertices;
        if (!((a == kTampao[0] && b == kTampao[1]) || (a == kTampao[1] && b == kTampao[0])) || onde != v.saida || hW(D, 1018, 1) >> 26 != 0xCu || (hW(D, 1020, 3) & 0x7FFFFFFFu) != 0u ||
            (hW(D, 980, 3) & 0xFFFFu) == 0u) // not lit: another path
            return Opcoes;
        return lista(D) ? Tomado : Opcoes;
    }

    // Where the vertices land: the matrix with the centre and the fog in it.
    struct Tela
    {
        __m128 x, y, z, t;
        Tela(const VU1State &s, const float *D)
        {
            const __m128 nevoa = qw(D, 1014), k = _mm_blend_ps(_mm_set1_ps(1.0f), todos(nevoa, 2), 8);
            const auto coluna = [&](int r) { return vezes(mais(hFin(_mm_loadu_ps(s.vf[r])), zero()), k); };
            const __m128 t31 = hFin(_mm_loadu_ps(s.vf[31])), perto = vezes(todos(nevoa, 3), todos(nevoa, 2));
            x = coluna(28); y = coluna(29); z = coluna(30);
            t = _mm_blend_ps(mais(t31, hFin(_mm_loadu_ps(s.vf[2]))), _mm_sub_ps(vezes(t31, k), perto), 8);
        }
        __m128 vertice(__m128 p) const { return mais(mais(mais(t, vezes(x, todos(p, 0))), vezes(y, todos(p, 1))), vezes(z, todos(p, 2))); }
    };
    void escreveA(const Variante &v, const Tela &m, const float *D, uint32_t top, uint32_t N, float *saida) const
    {
        const Vetor x = abre(m.x), y = abre(m.y), z = abre(m.z), t = abre(m.t);
        const __m128 xw = todos(m.x, 3), yw = todos(m.y, 3), zw = todos(m.z, 3), tw = todos(m.t, 3), um = _mm_set1_ps(1.0f), teto = _mm_set1_ps(255.0f);
        const uint32_t lado = hW(D, 1023, 2) & 0xFFFFu; // the sign that is drawn: 0 or 32
        const __m128i visto = _mm_set1_epi32(lado == 0u ? 0 : -1), nenhum = _mm_set1_epi32(lado == 0u || lado == 32u ? 0 : -1);
        const __m128 cauda[2] = {_mm_unpacklo_ps(um, setima), _mm_unpacklo_ps(um, _mm_load_ss(D + 4u * 976u + 3u))}; // 1 and the fourth word
        __m128 ultimoX = zero(), ultimoY = zero();
        const float *p = D + 4u * top;
        saida += 4;
        for (uint32_t i = 0; i < N; i += 4, p += 64, saida += 48)
        {
            const __m128 X = _mm_load_ps(px + i), Y = _mm_load_ps(py + i), Z = _mm_load_ps(pz + i);
            const auto linha = [&](__m128 a, __m128 b, __m128 c, __m128 d) { return mais(mais(mais(d, vezes(a, X)), vezes(b, Y)), vezes(c, Z)); };
            const __m128 sx = linha(x.x, y.x, z.x, t.x), sy = linha(x.y, y.y, z.y, t.y);
            __m128 a = hFtoi(sx, 16.0f), b = hFtoi(sy, 16.0f), c = hFtoi(linha(x.z, y.z, z.z, t.z), 16.0f), F = _mm_max_ps(_mm_min_ps(linha(xw, yw, zw, tw), teto), zero());
            if (v.faces)
            {
                // The triangle that vertex i closes: its edges as the original takes them, by the parity of i.
                const auto atras = [](__m128 a, __m128 b) { return _mm_castsi128_ps(_mm_alignr_epi8(_mm_castps_si128(a), _mm_castps_si128(b), 12)); };
                const auto atras2 = [](__m128 a, __m128 b) { return _mm_castsi128_ps(_mm_alignr_epi8(_mm_castps_si128(a), _mm_castps_si128(b), 8)); };
                const auto deUma = [](__m128 a0, __m128 a1, __m128 a2) { return _mm_sub_ps(_mm_blend_ps(a1, a0, 10), _mm_blend_ps(a2, a1, 10)); };
                const auto deOutra = [](__m128 a0, __m128 a1, __m128 a2) { return _mm_sub_ps(_mm_blend_ps(a1, a2, 10), _mm_blend_ps(a0, a1, 10)); };
                const __m128 x1 = atras(sx, ultimoX), x2 = atras2(sx, ultimoX), y1 = atras(sy, ultimoY), y2 = atras2(sy, ultimoY);
                const __m128i costas = _mm_srai_epi32(_mm_castps_si128(_mm_sub_ps(vezes(deUma(sx, x1, x2), deOutra(sy, y1, y2)), vezes(deOutra(sx, x1, x2), deUma(sy, y1, y2)))), 31);
                __m128i corte = _mm_or_si128(_mm_xor_si128(costas, visto), nenhum);
                if (i == 0u) corte = _mm_blend_epi16(corte, _mm_setzero_si128(), 15);
                F = mais(F, _mm_and_ps(_mm_castsi128_ps(corte), _mm_set1_ps(2048.0f)));
                ultimoX = sx; ultimoY = sy;
            }
            __m128 d = hFtoi(F, 16.0f);
            _MM_TRANSPOSE4_PS(a, b, c, d);
            __m128 r0 = hFtoi(_mm_load_ps(cr + i), 1.0f), r1 = hFtoi(_mm_load_ps(cg + i), 1.0f), r2 = hFtoi(_mm_load_ps(cb + i), 1.0f), r3 = hFtoi(_mm_load_ps(ca + i), 1.0f);
            _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
            const __m128 ondes[4] = {a, b, c, d}, cor[4] = {r0, r1, r2, r3};
            for (uint32_t j = 0; j < 4u && i + j < N; ++j)
            {
                float *const q = saida + 12u * j;
                _mm_storeu_ps(q, _mm_movelh_ps(_mm_loadu_ps(p + 16u * j + 4u), cauda[j & 1u]));
                _mm_storeu_ps(q + 4, cor[j]); _mm_storeu_ps(q + 8, ondes[j]);
            }
        }
    }

    // `kick`, `ciclo` and what comes back: as in MalhaC.
    template <class Kick> Motivo desenha(const Variante &v, VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint64_t &ciclo, Kick &&kick)
    {
        float *const D = reinterpret_cast<float *>(mem);
        if (s.pc != 0u)
        {
            onde = hW(D, 1023, 1) & 0xFFFFu;
            return lote(v, s, D, top, N, false, ciclo, kick);
        }
        if ((hW(D, 1023, 0) & 0xFFFFu) != 8u)
            return Opcoes;
        const VU1State antes = s;
        const uint64_t t = ciclo;
        onde = v.saida;
        prepara(v, s, D);
        ciclo += v.preparo;
        const Motivo m = lote(v, s, D, top, N, true, ciclo, kick);
        if (m != Tomado) { s = antes; ciclo = t; }
        return m;
    }
    template <class Kick> Motivo lote(const Variante &v, VU1State &s, float *D, uint32_t top, uint32_t N, bool inicio, uint64_t &ciclo, Kick &&kick)
    {
        if (const Motivo m = cobre(v, s, D, top, N); m != Tomado)
            return m;
        if (!ossos(D, top, N))
            return Opcoes;
        const uint32_t G = (N + 3u) & ~3u, livre = uint32_t(s.vi[14]) & 0xFFFFu, outro = uint32_t(s.vi[13]) & 0xFFFFu;
        if (inicio)
            hIs(D, 1023, 1, onde);
        separa(D, top, N, G);
        ilumina(s, D, N, G);
        deixa(D, top, N, G);
        const Tela tela(s, D);
        const auto vertice = [&](uint32_t i) { return tela.vertice(qw(D, top + 4u * i)); };
        // What the program had read ahead when it stopped.
        if (v.faces)
        {
            const __m128 nev = _mm_min_ps(vertice(N & 1u ? N : N + 1u), _mm_set1_ps(255.0f)), aresta = _mm_sub_ps(vertice(N & 1u ? N - 2u : N - 1u), vertice(N & 1u ? N - 1u : N));
            s.vf[10][3] = hS(N & 1u ? _mm_max_ps(nev, zero()) : nev, 3);
            const float z = hS(aresta, 2);
            MalhaL::poeCatorze(s, &z);
        }
        else
        {
            _mm_store_ss(&s.vf[10][3], _mm_sub_ss(zero(), hFin(_mm_load_ss(D + 4u * 979u + 3u))));
            MalhaL::poeCatorze(s, D + 4u * (top + 4u * G + 10u) + 2u);
        }
        std::memcpy(&s.vf[15][3], D + 4u * (top + 4u * G + 14u) + 3u, 4);
        etiqueta(D, livre, N, 1018u);
        escreveA(v, tela, D, top, N, D + 4u * livre);
        s.vi[12] = int32_t(onde); s.vi[13] = int32_t(livre); s.vi[14] = int32_t(outro);
        const uint64_t t = 68u + 30u * N + 10u * ((N + 3u) / 4u) + dasLuzes(N) + v.desenho[0] * N + v.desenho[1];
        ciclo = kick(ciclo + t, livre) + kDepois;
        return Tomado;
    }
    static bool fica(const VU1State &s, uint32_t top, uint32_t N, uint32_t q, uint32_t c, bool &doLote) { return MalhaC::fica(MalhaC::kVariante[1], s, top, N, q, c, doLote); }
};

// Rigid meshes without lights that are never cut (the program that waits at 0x1d18, 1023.x = 6), in plain C++: a triangle is
// left out when one of its last two vertices is outside the screen volume. It reads the clip flags that the lot before left, for
// the first vertex, which draws nothing either way.
//
// INPUT
//   as in MalhaL, without the fog; q1008..1017 in a first run only
// OUTPUT
//   one PACKED packet: tag, then (s/w, t/w, 1/w), colour, (x, y, z, no-draw bit) per vertex
// WHAT IS KEPT
//   all of VU memory, word by word: the colours are left scaled, in groups of four
//   the matrix and the centre (only written by a first run), vi12..15, pc, the clip flags
//   vf7.w, vf10.w and vf14.z (not written), and vf15.w: w of the next even vertex, read ahead
// WHAT IS NOT KEPT (other registers, flags) keeps the value it had before the lot.
struct MalhaM
{
    static constexpr uint32_t kMax = 68u, kVolta = 0x1d18u, kFicha = 0x138u / 8u, kSaida = 0xfd0u / 8u, kTampao[2] = {552u, 764u};
    static constexpr uint64_t kPreparo = 23u;
    static __m128 todos(__m128 v, int c) { return MalhaL::todos(v, c); }
    static __m128 qw(const float *D, uint32_t a) { return MalhaL::qw(D, a); }
    static __m128 mais(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
    static __m128 vezes(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }

    static void prepara(VU1State &s, const float *D)
    {
        preparaTela(s, D, {28, 29, 30, 31}, 2);
        s.vf[28][2] = s.vf[29][2] = s.vf[30][2] = s.vf[2][3] = 0.0f;
        s.vi[12] = int32_t(kSaida); s.vi[13] = int32_t(kTampao[0]); s.vi[14] = int32_t(kTampao[1]); s.vi[15] = int32_t(kFicha);
        s.pc = kVolta;
    }
    // Lots that this code covers. Nothing is written before that.
    static Motivo cobre(const VU1State &s, const float *D, uint32_t top, uint32_t N, bool inicio)
    {
        const auto vi = [&s](int r) { return uint32_t(s.vi[r]) & 0xFFFFu; };
        const uint32_t a = vi(13), b = vi(14); // the two output buffers
        if (!inicio && (s.pc != kVolta || vi(15) != kFicha))
            return Entrada;
        if (N < 1u || N > kMax || top + 4u * ((N + 3u) & ~3u) > kTampao[0])
            return Vertices;
        if (inicio ? (hW(D, 1023, 0) & 0xFFFFu) != 6u : (hW(D, 1023, 1) & 0xFFFFu) != kSaida || !((a == kTampao[0] && b == kTampao[1]) || (a == kTampao[1] && b == kTampao[0])))
            return Opcoes;
        return hW(D, 1018, 1) >> 26 != 0xCu || (hW(D, 980, 3) & 0xFFFFu) != 0u || (hW(D, 1020, 3) & 0x7FFFFFFFu) != 0u ? Opcoes : Tomado;
    }

    // Clip space: the matrix by columns, z the same for all.
    struct Espaco
    {
        __m128 x, y, z, t, k, oz;
        Espaco(const VU1State &s, const float *D) : x(hFin(_mm_loadu_ps(s.vf[28]))), y(hFin(_mm_loadu_ps(s.vf[29]))), z(hFin(_mm_loadu_ps(s.vf[30]))), t(hFin(_mm_loadu_ps(s.vf[31]))),
            k(_mm_setr_ps(hS(qw(D, 1021), 1), hS(qw(D, 1022), 1), hS(qw(D, 1022), 2), 1.0f)), oz(todos(mais(qw(D, 1021), _mm_setzero_ps()), 2)) {}
        // The vertex as the planes see it.
        __m128 vertice(__m128 p) const
        {
            const __m128 v = mais(mais(mais(t, vezes(x, todos(p, 0))), vezes(y, todos(p, 1))), vezes(z, todos(p, 2)));
            const __m128 c = vezes(_mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 1, 0)), k);
            return _mm_blend_ps(c, mais(oz, c), 4);
        }
    };
    static void escreve(const VU1State &s, const Espaco &m, float *D, uint32_t top, uint32_t N, float *saida)
    {
        const auto abre = [](__m128 v, __m128 (&c)[4]) { for (int k = 0; k < 4; ++k) c[k] = _mm_set1_ps(hS(v, k)); };
        __m128 x[4], y[4], z[4], t[4], k[4], c[4];
        abre(m.x, x); abre(m.y, y); abre(m.z, z); abre(m.t, t); abre(m.k, k); abre(hFin(_mm_loadu_ps(s.vf[2])), c);
        const __m128 um = _mm_set1_ps(1.0f), sinal = _mm_set1_ps(-0.0f), escala = qw(D, 1019), fundo = mais(t[2], _mm_setzero_ps());
        const __m128 quarta[2] = {_mm_set1_ps(D[4u * 977u + 3u]), _mm_set1_ps(s.vf[10][3])}; // the fourth word of the texture coordinates
        __m128 ultimo = _mm_castsi128_ps(_mm_set1_epi32((s.clip & 63u) != 0u ? -1 : 0));
        float *v = D + 4u * top;
        saida += 4;
        for (uint32_t i = 0; i < N; i += 4, v += 64, saida += 48)
        {
            __m128 a = _mm_loadu_ps(v), b = _mm_loadu_ps(v + 16), e = _mm_loadu_ps(v + 32), f = _mm_loadu_ps(v + 48);
            _MM_TRANSPOSE4_PS(a, b, e, f);
            a = hFin(a); b = hFin(b); e = hFin(e);
            const auto linha = [&](int j) { return mais(mais(mais(t[j], vezes(x[j], a)), vezes(y[j], b)), vezes(z[j], e)); };
            const __m128 X = linha(0), Y = linha(1), W = linha(3), Q = hFin(_mm_div_ps(um, W)), l = _mm_andnot_ps(sinal, W), n = _mm_or_ps(sinal, W);
            const __m128 px = vezes(X, k[0]), py = vezes(Y, k[1]), pz = mais(m.oz, vezes(W, k[2]));
            const auto fora = [&](__m128 p) { return _mm_or_ps(_mm_cmpgt_ps(p, l), _mm_cmplt_ps(p, n)); };
            const __m128 sai = _mm_or_ps(_mm_or_ps(fora(px), fora(py)), fora(pz)), antes = _mm_castsi128_ps(_mm_alignr_epi8(_mm_castps_si128(sai), _mm_castps_si128(ultimo), 12));
            ultimo = sai;
            __m128 g = hFtoi(mais(c[0], vezes(X, Q)), 16.0f), h = hFtoi(mais(c[1], vezes(Y, Q)), 16.0f), o = hFtoi(mais(c[2], vezes(fundo, Q)), 16.0f);
            __m128 d = _mm_castsi128_ps(_mm_xor_si128(_mm_set1_epi32(0x7FFF), _mm_castps_si128(_mm_or_ps(sai, antes)))); // 0x8000 in a 16-bit register, or one less
            _MM_TRANSPOSE4_PS(g, h, o, d);
            const __m128 onde[4] = {g, h, o, d};
            for (uint32_t j = 0; j < 4u; ++j)
            {
                const __m128 cor = vezes(_mm_cvtepi32_ps(_mm_loadu_si128(reinterpret_cast<const __m128i *>(v + 16u * j + 8u))), escala);
                if (i + j < N)
                {
                    float *const q = saida + 12u * j;
                    _mm_storeu_ps(q, _mm_blend_ps(vezes(_mm_blend_ps(hFin(_mm_loadu_ps(v + 16u * j + 4u)), um, 4), _mm_set1_ps(hS(Q, int(j)))), quarta[j & 1u], 8));
                    _mm_storeu_ps(q + 4, hFtoi(cor, 1.0f)); _mm_storeu_ps(q + 8, onde[j]);
                }
                _mm_storeu_ps(v + 16u * j + 8u, cor);
            }
        }
    }

    // `kick`, `ciclo` and what comes back: as in MalhaC.
    template <class Kick> static Motivo desenha(VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint64_t &ciclo, Kick &&kick)
    {
        float *const D = reinterpret_cast<float *>(mem);
        const bool inicio = s.pc == 0u;
        if (const Motivo m = cobre(s, D, top, N, inicio); m != Tomado)
            return m;
        if (inicio)
        {
            prepara(s, D);
            hIs(D, 1023, 1, kSaida);
            ciclo += kPreparo;
        }
        const uint32_t livre = uint32_t(s.vi[14]) & 0xFFFFu, outro = uint32_t(s.vi[13]) & 0xFFFFu;
        const Espaco espaco(s, D);
        const auto vertice = [&](uint32_t i) { return espaco.vertice(qw(D, top + 4u * i)); };
        uint32_t clip = s.clip;
        for (uint32_t i = N > 4u ? N - 4u : 0u; i < N; ++i) { const __m128 v = vertice(i); clip = clip << 6 | hClip(v, v); }
        const float w = hS(vertice(N & 1u ? N - 1u : N), 3);
        escreve(s, espaco, D, top, N, D + 4u * livre);
        MalhaC::etiqueta(D, livre, N, 1018u);
        s.clip = clip & 0xFFFFFFu;
        s.vf[15][3] = w;
        s.vi[12] = int32_t(kSaida); s.vi[13] = int32_t(livre); s.vi[14] = int32_t(outro);
        ciclo = kick(ciclo + 12u * N + 10u * ((N + 3u) / 4u) + 49u, livre) + 3u;
        return Tomado;
    }

    // ---- What is kept, for PS2X_VU_HLE_VERIFY ----
    static bool fica(const VU1State &s, uint32_t top, uint32_t N, uint32_t q, uint32_t c, bool &doLote)
    {
        const uint32_t b = uint32_t(s.vi[13]) & 0xFFFFu;
        (void)c;
        doLote = (q >= top && q < top + 4u * ((N + 3u) & ~3u) && ((q - top) & 3u) == 2u) || (q >= b && q <= b + 3u * N);
        return true;
    }
};

// The rooms and roads with fog (the programs that wait at 0x2810, 0x2aa8 and 0x2b50): meshes with one matrix, no clip test and
// every triangle drawn, in plain C++, without lights but for some lots of F2. That is the exit of 1023.x = 9; the first program sends the mesh out twice,
// the second time with the other pair of texture coordinates.
//
// INPUT
//   q956 GIF tag of the second packet; q957, q960 GS state sent before each packet (first program only)
//   q963..965      by columns, what moves the texture coordinates: x and y the first pair, z and w the second one (not in F2)
//   q1008..1017    matrix, fog and projection, as in the first run of the other programs; q1018 GIF tag, q1019 colour scale
//   vertices       N of 4 qwords from TOP: position, (s, t, s2, t2), colour as integers, normal (not read)
// OUTPUT
//   PACKED packets: tag, then (s/w, t/w, 1/w), colour, (x, y, z, fog) per vertex
//   1023.x = 10 or 11 (F2 and F3): the test against the screen volume instead, with the packet and the cut of the exit 0x15d0 of
//   MalhaS, no fourth word but the one of the vertex, and what MalhaS keeps of such a lot. vf14.z goes to the scratch, as in MalhaL
//   the same in F1: every packet twice, as without the test, and two of each for a mesh of more than 28 vertices; one that is cut
//   goes through a strip at q793, sent out at 29 vertices or more
//   F2 alone: 1023.x with neither 1 nor 2: the exit of 9 with a zero for the fog; 1023.x = 14 or 15: the tested exit, the mesh as
//   loose triangles, as in MalhaL; and the lights of q980.. before the exits 9 to 11, as in MalhaC on a mesh without bones
// WHAT IS KEPT
//   all of VU memory, word by word: the colours are left scaled and the first texture coordinates moved, in groups of four, so
//   that up to three vertices after the mesh change too; F1 walks in pairs, and writes one more vertex when N is odd
//   the fourth word of the texture coordinates: vf15.w, which the lots do not change, for even vertices, and the alpha after the
//   mesh, scaled, for odd ones; in the second packet the fog of the vertex after the mesh and of the last one
//   vf7.w, vf10.w and vf14.z, as MalhaL; the matrix and the centre (only written by a first run), vi12..15, pc, the clip flags (not written)
//   the tested exit of F1: vf15.w is the fog of the vertex after the last packet, or the w that the test left; of the scratch of
//   the cut, the x of the weights is written and not kept, nor are the words of the vertex after an odd strip, not sent,
//   that come from the scratch of another mesh
// WHAT IS NOT KEPT (other registers, flags) keeps the value it had before the lot.
struct MalhaF : MalhaS
{
    struct Variante
    {
        uint32_t volta, ficha, saida; // pc of the entry, what vi15 holds there, q1023.y
        uint32_t tampao[3], quantos;  // output buffers, as a first run sets them: vi[15 - quantos..14]
        uint32_t maximo;              // vertices
        bool duas;                    // two packets
        uint32_t testada;             // the other exit that is covered: the test against the screen volume; 0: none
        Corte corte;
        uint32_t move;                // by columns, what moves the texture coordinates; 0: nothing does
    };
    static constexpr Variante kVariante[3] = {{0x2810u, 40u, 0xf30u / 8u, {448u, 617u, 786u}, 3u, 56u, true, 0u, {}, 963u},
                                              {0x2aa8u, 39u, 0xe50u / 8u, {552u, 764u, 764u}, 2u, 68u, false, 0x1300u / 8u, {140u, 46u, 67u}, 0u},
                                              {0x2b50u, 39u, 0xef8u / 8u, {544u, 750u, 750u}, 2u, 68u, false, 0x13a8u / 8u, {134u, 44u, 67u}, 956u}};
    bool testada = false; // the exit of this lot
    // Of F2 alone. 1023.x = 14 or 15: the tested exit, with the mesh as loose triangles; 1023.x with neither 1 nor 2: no fog, and
    // a zero in its place. And its lights, as in MalhaC, before the exits 9 to 11.
    static constexpr uint32_t kLista = 0x1ed8u / 8u, kSimples = 0xd30u / 8u;
    bool lista_ = false, simples = false, acesa = false;
    // Whether a lot of F2 needs the code that kPrograma does not sum.
    static bool pede(const VU1State &s, const float *D)
    {
        const uint32_t x = hW(D, 1023, 0), y = hW(D, 1023, 1) & 0xFFFFu;
        return MalhaL::comLuz(D) || (s.pc == 0u ? (x & 3u) == 0u || (x & 14u) == 14u : y == kLista || y == kSimples);
    }

    // Lots that this code covers. Nothing is written before that.
    Motivo cobre(const Variante &v, const VU1State &s, const float *D, uint32_t top, uint32_t N)
    {
        const auto vi = [&s](uint32_t r) { return uint32_t(s.vi[r]) & 0xFFFFu; };
        const bool inicio = s.pc == 0u;
        if (!inicio && (s.pc != v.volta || vi(15) != v.ficha))
            return Entrada;
        if (N < 3u || N > v.maximo || top + 4u * ((N + 3u) & ~3u) > v.tampao[0])
            return Vertices;
        const uint32_t x = hW(D, 1023, 0) & 0xFFFFu, y = hW(D, 1023, 1) & 0xFFFFu;
        const bool dupla = v.duas && (inicio ? (x & 14u) == 10u : y == kDupla);
        uint32_t vistos = inicio ? (1u << v.quantos) - 1u : 0u;
        for (uint32_t k = 0; k < v.quantos; ++k)
            for (uint32_t b = 0; b < v.quantos; ++b)
                vistos |= uint32_t(vi(15u - v.quantos + k) == (dupla ? kTampaoDupla[b] : v.tampao[b])) << b;
        const bool soF2 = v.testada == 0x1300u / 8u;
        lista_ = soF2 && (inicio ? (x & 14u) == 14u : y == kLista);
        simples = soF2 && (inicio ? (x & 3u) == 0u : y == kSimples);
        acesa = soF2 && MalhaL::comLuz(D);
        testada = dupla || lista_ || (v.testada != 0u && (inicio ? (x & 14u) == 10u : y == v.testada));
        if ((lista_ && N % 3u != 0u) || (acesa && (lista_ || simples || !lista(D) || !rigida(D, top, N, (N + 3u) & ~3u))))
            return Opcoes;
        const bool certo = vistos == (1u << v.quantos) - 1u && (testada || simples || (inicio ? (x & 3u) == 1u : y == v.saida)) &&
                           (acesa || !MalhaL::comLuz(D)) && (hW(D, 1020, 3) & 0x7FFFFFFFu) == 0u && hW(D, 1018, 1) >> 26 == 0xCu && (hW(D, 1014, 2) & 0x7F800000u) != 0u &&
                           (!v.duas || (hW(D, 956, 1) >> 26 == 0xCu && hTamanho(D, 957) <= 3u && hTamanho(D, 960) <= 3u));
        return certo ? Tomado : Opcoes;
    }

    // The colours scaled and the first texture coordinates moved, over the mesh.
    static void deixa(const Variante &v, float *D, uint32_t top, uint32_t G)
    {
        const __m128 k = qw(D, 1019), a = qw(D, v.move), b = qw(D, v.move + 1u), c = qw(D, v.move + 2u);
        float *p = D + 4u * top;
        for (uint32_t i = 0; i < G; ++i, p += 16)
        {
            _mm_storeu_ps(p + 8, vezes(_mm_cvtepi32_ps(_mm_loadu_si128(reinterpret_cast<const __m128i *>(p + 8))), k));
            if (v.move == 0u)
                continue;
            const __m128 st = hFin(_mm_loadu_ps(p + 4));
            _mm_storel_pi(reinterpret_cast<__m64 *>(p + 4), mais(mais(c, vezes(a, todos(st, 0))), vezes(b, todos(st, 1))));
        }
    }

    // The lights, over the mesh: the colours and the normals, as MalhaC leaves them.
    void acende(VU1State &s, float *D, uint32_t top, uint32_t N, uint32_t G)
    {
        separa(D, top, N, G, 4u);
        ilumina(s, D, N, G);
        deixaRigida(D, top, G);
        MalhaL::poeCatorze(s, D + 4u * (top + 4u * G + 10u) + 2u);
        _mm_store_ss(&s.vf[10][3], _mm_sub_ss(zero(), hFin(_mm_load_ss(D + 4u * 979u + 3u))));
    }
    uint64_t ciclosLuz(uint32_t N) const { return acesa ? 28u + 18u * ((N + 3u) / 4u) + dasLuzes(N) : 0u; } // what they add

    // The exit without fog, from the mesh that was left. par, impar: the fourth word of the texture coordinates.
    static void escreveSimples(const VU1State &s, const float *D, uint32_t top, uint32_t N, float *saida, __m128 par, __m128 impar)
    {
        const __m128 x = hFin(_mm_loadu_ps(s.vf[28])), y = hFin(_mm_loadu_ps(s.vf[29])), z = hFin(_mm_loadu_ps(s.vf[30])), t = mais(hFin(_mm_loadu_ps(s.vf[31])), _mm_setzero_ps()), centro = mais(hFin(_mm_loadu_ps(s.vf[2])), _mm_setzero_ps());
        const __m128 um = _mm_set1_ps(1.0f), quarta[2] = {todos(par, 0), todos(impar, 0)};
        const __m128 xs = _mm_blend_ps(x, _mm_setzero_ps(), 4), ys = _mm_blend_ps(y, _mm_setzero_ps(), 4);
        const float *v = D + 4u * top;
        saida += 4;
        for (uint32_t i = 0; i < N; ++i, v += 16, saida += 12)
        {
            const __m128 p = hFin(_mm_loadu_ps(v)), c = mais(mais(mais(t, vezes(xs, todos(p, 0))), vezes(ys, todos(p, 1))), vezes(z, todos(p, 2))), Q = hFin(_mm_div_ps(um, todos(c, 3)));
            _mm_storeu_ps(saida, _mm_blend_ps(vezes(_mm_blend_ps(hFin(_mm_loadu_ps(v + 4)), um, 4), Q), quarta[i & 1u], 8));
            _mm_storeu_ps(saida + 4, hFtoi(hFin(_mm_loadu_ps(v + 8)), 1.0f));
            _mm_storeu_ps(saida + 8, _mm_blend_ps(hFtoi(mais(centro, vezes(c, Q)), 16.0f), _mm_setzero_ps(), 8));
        }
    }
    static uint64_t ciclosSimples(uint32_t N, bool inicio) { return (inicio ? 71u : 52u) + 9u * N + 10u * ((N + 3u) / 4u); }

    // The matrix as the lots use it: w times the fog slope.
    struct Projecao
    {
        Vetor x, y, z, t;
        __m128 xw, yw, zw, tw, k, minimo, maximo;
        Projecao(const VU1State &s, const float *D)
        {
            const __m128 nevoa = qw(D, 1014);
            k = todos(nevoa, 2); minimo = vezes(todos(nevoa, 3), k); maximo = mais(_mm_set1_ps(255.0f), minimo);
            const auto reg = [&s](int r) { return hFin(_mm_loadu_ps(s.vf[r])); };
            x = abre(reg(28)); y = abre(reg(29)); z = abre(reg(30)); t = abre(reg(31));
            xw = vezes(todos(reg(28), 3), k); yw = vezes(todos(reg(29), 3), k); zw = vezes(todos(reg(30), 3), k); tw = vezes(todos(reg(31), 3), k);
        }
        __m128 w(__m128 X, __m128 Y, __m128 Z) const { return mais(mais(mais(tw, vezes(xw, X)), vezes(yw, Y)), vezes(zw, Z)); }
        __m128 nevoa(__m128 W) const { return _mm_min_ps(_mm_max_ps(W, minimo), maximo); } // before the least fog is taken away
    };

    // The packet at `saida`, M vertices; colours and positions go to `outro` too, if there is one. par, impar: the fourth
    // word of the texture coordinates.
    static void escreve(const VU1State &s, const Projecao &m, const float *D, uint32_t top, uint32_t M, float *saida, float *outro, __m128 par, __m128 impar)
    {
        const Vetor menos = abre(_mm_sub_ps(_mm_setzero_ps(), hFin(_mm_loadu_ps(s.vf[2]))));
        const __m128 dois = _mm_unpacklo_ps(par, impar), quarta = _mm_movelh_ps(dois, dois);
        const float *v = D + 4u * top;
        saida += 4;
        if (outro) outro += 4;
        for (uint32_t i = 0; i < M; i += 4, v += 64, saida += 48)
        {
            __m128 X = _mm_loadu_ps(v), Y = _mm_loadu_ps(v + 16), Z = _mm_loadu_ps(v + 32), W = _mm_loadu_ps(v + 48);
            _MM_TRANSPOSE4_PS(X, Y, Z, W);
            X = hFin(X); Y = hFin(Y); Z = hFin(Z);
            W = m.w(X, Y, Z);
            const __m128 Q = hFin(_mm_div_ps(m.k, W));
            const auto linha = [&](__m128 t, __m128 a, __m128 b, __m128 c) { return mais(mais(mais(t, vezes(a, X)), vezes(b, Y)), vezes(c, Z)); };
            __m128 a = hFtoi(_mm_sub_ps(vezes(linha(m.t.x, m.x.x, m.y.x, m.z.x), Q), menos.x), 16.0f), b = hFtoi(_mm_sub_ps(vezes(linha(m.t.y, m.x.y, m.y.y, m.z.y), Q), menos.y), 16.0f);
            __m128 c = hFtoi(_mm_sub_ps(vezes(mais(m.t.z, vezes(m.z.z, Z)), Q), menos.z), 16.0f), d = hFtoi(_mm_sub_ps(m.nevoa(W), m.minimo), 16.0f);
            _MM_TRANSPOSE4_PS(a, b, c, d);
            const __m128 st01 = _mm_unpacklo_ps(_mm_loadu_ps(v + 4), _mm_loadu_ps(v + 20)), st23 = _mm_unpacklo_ps(_mm_loadu_ps(v + 36), _mm_loadu_ps(v + 52));
            __m128 e = vezes(hFin(_mm_movelh_ps(st01, st23)), Q), f = vezes(hFin(_mm_movehl_ps(st23, st01)), Q), g = Q, h = quarta;
            _MM_TRANSPOSE4_PS(e, f, g, h);
            const __m128 r0 = hFtoi(qw(v, 2), 1.0f), r1 = hFtoi(qw(v, 6), 1.0f), r2 = hFtoi(qw(v, 10), 1.0f), r3 = hFtoi(qw(v, 14), 1.0f);
            const auto poe = [&](float *p) {
                _mm_storeu_ps(p, e); _mm_storeu_ps(p + 4, r0); _mm_storeu_ps(p + 8, a); _mm_storeu_ps(p + 12, f); _mm_storeu_ps(p + 16, r1); _mm_storeu_ps(p + 20, b);
                _mm_storeu_ps(p + 24, g); _mm_storeu_ps(p + 28, r2); _mm_storeu_ps(p + 32, c); _mm_storeu_ps(p + 36, h); _mm_storeu_ps(p + 40, r3); _mm_storeu_ps(p + 44, d);
            };
            if (i + 4u <= M) poe(saida);
            else
            {
                alignas(16) float sobra[48]; // never past the last vertex
                poe(sobra);
                std::memcpy(saida, sobra, 48u * (M - i));
            }
            if (!outro)
                continue;
            const __m128 cores[4] = {r0, r1, r2, r3}, onde[4] = {a, b, c, d};
            for (uint32_t j = 0; j < 4u && i + j < M; ++j, outro += 12) { _mm_storeu_ps(outro + 4, cores[j]); _mm_storeu_ps(outro + 8, onde[j]); }
        }
    }

    // The second texture coordinates, with the 1/w of the first packet.
    static void segundo(VU1State &s, const float *D, uint32_t top, uint32_t N, const float *primeiro, float *saida, __m128 par, __m128 impar)
    {
        const auto zw = [](__m128 v) { return _mm_movehl_ps(v, v); };
        const __m128 a = zw(qw(D, 963)), b = zw(qw(D, 964)), c = zw(qw(D, 965)), um = _mm_set1_ps(1.0f);
        const auto move = [&](uint32_t i) { const __m128 v = qw(D, top + 4u * i + 1u); return mais(mais(c, vezes(a, todos(v, 2))), vezes(b, todos(v, 3))); };
        const __m128 quarta[2] = {todos(par, 0), todos(impar, 0)};
        for (uint32_t i = 0; i < N; ++i)
        {
            const __m128 Q = mais(_mm_set1_ps(primeiro[12u * i + 6u]), _mm_setzero_ps()); // no -0
            _mm_storeu_ps(saida + 12u * i + 4u, _mm_blend_ps(vezes(_mm_blend_ps(move(i), um, 4), Q), quarta[i & 1u], 8));
        }
        // It works ahead of itself.
        const uint32_t depois = N + (~N & 1u);
        std::memcpy(&s.vf[7][3], D + 4u * (top + 4u * (depois + 1u) + 1u) + 3u, 4);
        s.vf[10][3] = hS(move(depois), 1);
    }

    // Cycles up to the first XGKICK.
    static uint64_t ciclos(int f, uint32_t N, bool inicio)
    {
        static constexpr uint8_t k[3][2] = {{72, 91}, {58, 76}, {67, 85}};
        return k[f][inicio] + 11u * (f == 0 ? N + (N & 1u) : N) + (f == 1 ? 10u : 22u) * ((N + 3u) / 4u);
    }

    // From the state to its packet, from the first packet to the state of the second one, and after the last XGKICK.
    static constexpr uint64_t kEntre = 4u, kDepois = 3u;
    static uint64_t ciclosSegundo(uint32_t N) { return 17u + 6u * N; }

    // The exit that tests the mesh against the screen volume. Clip space, and where the mesh is: as MalhaS::testa().
    Lote testaF(const VU1State &s, const float *D, uint32_t top, uint32_t N, uint32_t &marcas, bool etiquetas)
    {
        const auto reg = [&s](int r) { return hFin(_mm_loadu_ps(s.vf[r])); };
        const Vetor x = abre(reg(28)), y = abre(reg(29)), z = abre(reg(30)), t = abre(reg(31));
        const __m128 xw = todos(reg(28), 3), yw = todos(reg(29), 3), zw = todos(reg(30), 3), t3 = todos(reg(31), 3), c21 = qw(D, 1021), c22 = qw(D, 1022);
        const __m128 kx = todos(c21, 1), ky = todos(c22, 1), kz = todos(c22, 2), oz = todos(c21, 2), sinal = _mm_set1_ps(-0.0f);
        uint32_t algum = 0u, todas = 63u;
        alignas(16) float a[4], b[4], c[4], fora[4]; // the vertex after the mesh
        const auto quatro = [&](__m128 X, __m128 Y, __m128 Z, float *px, float *py, float *pw) {
            const auto linha = [&](__m128 t, __m128 a, __m128 b, __m128 c) { return mais(mais(mais(t, vezes(a, X)), vezes(b, Y)), vezes(c, Z)); };
            const __m128 a = linha(t.x, x.x, y.x, z.x), b = linha(t.y, x.y, y.y, z.y), W = linha(t3, xw, yw, zw);
            _mm_store_ps(px, a); _mm_store_ps(py, b); _mm_store_ps(pw, W);
            const __m128 l = _mm_andnot_ps(sinal, W), n = _mm_or_ps(sinal, W), e = vezes(a, kx), f = vezes(b, ky), g = mais(oz, vezes(kz, W));
            const auto bit = [](__m128 m, int v) { return _mm_and_si128(_mm_castps_si128(m), _mm_set1_epi32(v)); };
            return _mm_or_si128(_mm_or_si128(_mm_or_si128(bit(_mm_cmpgt_ps(e, l), 1), bit(_mm_cmplt_ps(e, n), 2)), _mm_or_si128(bit(_mm_cmpgt_ps(f, l), 4), bit(_mm_cmplt_ps(f, n), 8))),
                                _mm_or_si128(bit(_mm_cmpgt_ps(g, l), 16), bit(_mm_cmplt_ps(g, n), 32)));
        };
        const float *v = D + 4u * top;
        for (uint32_t i = 0; i < N; i += 4, v += 64)
        {
            __m128 X = _mm_loadu_ps(v), Y = _mm_loadu_ps(v + 16), Z = _mm_loadu_ps(v + 32), W = _mm_loadu_ps(v + 48);
            _MM_TRANSPOSE4_PS(X, Y, Z, W);
            const __m128i m = quatro(hFin(X), hFin(Y), hFin(Z), tx + i, ty + i, tw + i), p = _mm_packus_epi16(_mm_packus_epi32(m, m), m);
            const int quais = _mm_cvtsi128_si32(p);
            std::memcpy(sai + i, &quais, 4);
        }
        for (uint32_t i = 0; i < N; ++i) { algum |= sai[i]; todas &= sai[i]; }
        const uint32_t depois = top + 4u * N;
        const __m128 p = etiquetas && (depois == (uint32_t(s.vi[13]) & 0xFFFFu) || depois == (uint32_t(s.vi[14]) & 0xFFFFu)) ? _mm_blend_ps(qw(D, 1018), qw(D, depois), 1) : qw(D, depois); // or the tag, written by then
        _mm_store_si128(reinterpret_cast<__m128i *>(fora), quatro(todos(p, 0), todos(p, 1), todos(p, 2), a, b, c));
        uint32_t ultimo;
        std::memcpy(&ultimo, fora, 4);
        par15 = N & 1u ? tw[N - 1u] : c[0];
        marcas = uint32_t(sai[N - 3u]) << 18 | uint32_t(sai[N - 2u]) << 12 | uint32_t(sai[N - 1u]) << 6 | ultimo;
        return todas != 0u ? Lote::Descartado : algum != 0u ? Lote::Cortado : Lote::Desenhado;
    }
    // A cut lot: the most cycles that its triangles can take; too many if the scratch of one does not fit. See MalhaL::cruzam().
    uint32_t cruzam(const float *D, uint32_t N, uint32_t folga, uint32_t maximo) const
    {
        const auto vertice = [this](uint32_t i) { return _mm_setr_ps(tx[i], ty[i], 0.0f, tw[i]); };
        uint32_t t = 0;
        for (uint32_t i = 2; i < N; ++i)
        {
            const uint32_t algum = sai[i - 2u] | sai[i - 1u] | sai[i];
            if ((algum & 48u) == 48u && !MalhaL::cabe(D, vertice(i - 2u), vertice(i - 1u), vertice(i), uint32_t(sai[i - 2u]) << 12 | uint32_t(sai[i - 1u]) << 6 | sai[i], folga))
                return ~0u >> 1;
            t += MalhaL::teto(algum);
        }
        return t <= maximo ? t : MalhaL::exato(D, N, maximo, sai, vertice);
    }
    static uint64_t ciclosTestada(int f, uint32_t N, bool inicio, Lote l)
    {
        const uint32_t t = (inicio ? 76u : 55u) + (f == 1 ? 10u : 22u) * ((N + 3u) / 4u) + (f == 1 ? 0u : 9u);
        return l == Lote::Desenhado ? t + 16u * N + 13u : t + 7u * N; // to the end, or to the first triangle, when it is cut
    }
    template <class Entrega> Motivo desenhaTestada(int f, VU1State &s, float *D, uint32_t top, uint32_t N, bool inicio, uint32_t maximo, uint64_t &total, Lote &l, Entrega &&entrega)
    {
        const Variante &v = kVariante[f];
        uint32_t marcas;
        l = testaF(s, D, top, N, marcas, true);
        uint64_t t = ciclosTestada(f, N, inicio, l) + ciclosLuz(N) + (lista_ && inicio ? 2u : 0u);
        if (lista_ && l == Lote::Cortado && !MalhaL::cabem(D, N, sai, [this](uint32_t i) { return _mm_setr_ps(tx[i], ty[i], 0.0f, tw[i]); }))
            return Orcamento;
        if (const uint32_t resto = uint32_t(t) + 100u; !lista_ && l == Lote::Cortado && cruzam(D, N, v.corte.folga, maximo - resto) > maximo - resto)
            return Orcamento;
        const uint32_t G = (N + 3u) & ~3u, livre = uint32_t(s.vi[14]) & 0xFFFFu, outro = uint32_t(s.vi[13]) & 0xFFFFu;
        const uint32_t saida = lista_ ? kLista : v.testada;
        if (inicio)
            hIs(D, 1023, 1, saida);
        if (acesa) acende(s, D, top, N, G);
        else deixa(v, D, top, G);
        deixaTestada(D, top, N);
        MalhaL::etiqueta(D, outro); MalhaL::etiqueta(D, livre);
        s.clip = marcas;
        s.vf[15][3] = par15;
        s.vi[12] = int32_t(saida);
        if (l != Lote::Desenhado)
        {
            total = l == Lote::Descartado ? t : lista_ ? MalhaL::cortaLista<false>(s, D, top, N, t, marcas, sai, entrega) : corta(v.corte, s, D, top, N, t, marcas, {s.vf[14][2], !MalhaL::catorze}, entrega);
            return Tomado;
        }
        for (uint32_t i = 0; i < N; i += 4)
        {
            __m128 r = qw(D, top + 4u * i + 2u), g = qw(D, top + 4u * i + 6u), b = qw(D, top + 4u * i + 10u), a = qw(D, top + 4u * i + 14u);
            _MM_TRANSPOSE4_PS(r, g, b, a);
            _mm_store_ps(cr + i, r); _mm_store_ps(cg + i, g); _mm_store_ps(cb + i, b); _mm_store_ps(ca + i, a);
        }
        // As the exit 0x15d0 of MalhaS.
        const __m128 nevoa = qw(D, 1014), k = todos(nevoa, 2);
        _mm_store_ss(&s.vf[15][3], mais(_mm_sub_ps(todos(mais(hFin(_mm_loadu_ps(s.vf[2])), _mm_setzero_ps()), 3), vezes(todos(nevoa, 3), k)), vezes(_mm_set1_ps(hS(qw(D, top + 4u * (N + (N & 1u))), 3)), k)));
        MalhaC::etiqueta(D, livre, N, 1018u);
        MalhaS::escreve<Testada>(s, D, top, N, D + 4u * livre, _mm_setzero_ps());
        std::memcpy(&s.vf[7][3], D + 4u * (top + 4u * (N & ~1u) + 1u) + 3u, 4);
        s.vi[13] = int32_t(livre); s.vi[14] = int32_t(outro);
        total = entrega(t, livre) + 2u;
        return Tomado;
    }

    // Cycles of that exit: 0, 1 the setup, in a first run and after it; 2 a strip begins; 3 a triangle that the planes leave nothing of;
    // 4, 5 a polygon and each of its vertices; 6 a strip ends; 7, 8 a packet and each of its pairs; 9..11 between the packets
    // of a mesh that is not cut, and before a single one; 12, 13 after the last strip and after another.
    static constexpr uint32_t kC[14] = {85u, 63u, 19u, 8u, 17u, 10u, 6u, 19u, 21u, 6u, 10u, 6u, 8u, 4u};
    // The other exit of F1: tested against the screen volume, and sent out through a strip, kTira, when it is cut. Every
    // packet goes out twice, as in the exit without the test; a mesh of more than kCabem vertices takes two of them.
    static constexpr uint32_t kTira = 793u, kCabem = 28u, kDupla = 0x1438u / 8u;
    static constexpr uint32_t kTampaoDupla[3] = {448u, 563u, 678u};
    static constexpr Corte kCorteDupla = {1u, 29u, 109u};
    // The vertex after a strip with an odd number of them: converted, not sent (the tag counts without it), and made of what other
    // lots left at q793 on. Its words that come from one that is not kept (MalhaL::solta()) are not kept either: s from the x of
    // the weights; blue and the fog from z. By buffer and word of the vertex, a bit for each vertex.
    static inline thread_local uint64_t sobra[3][3] = {};
    static uint32_t qual(uint32_t tampao) { return tampao == kTampaoDupla[0] ? 0u : tampao == kTampaoDupla[1] ? 1u : 2u; }
    static bool alheia(uint32_t tampao, uint32_t o, uint32_t c)
    {
        static constexpr uint32_t palavra[3] = {0u, 2u, 3u};
        const uint32_t parte = (o + 2u) % 3u;
        return o != 0u && c == palavra[parte] && (sobra[qual(tampao)][parte] >> ((o - 1u) / 3u) & 1u) != 0u;
    }
    // N vertices from qword `base`, already in clip space: z goes to the fog word. par, impar: the fourth word of the second texture
    // coordinates; `nove`: vf9.w, which with vf10.w is the one of the first. Rotates the buffers.
    template <class Entrega> static uint64_t leva(VU1State &s, float *D, uint32_t base, uint32_t N, __m128 par, __m128 impar, float &nove, uint64_t cy, Entrega &&entrega)
    {
        const uint32_t a = uint32_t(s.vi[12]) & 0xFFFFu, b = uint32_t(s.vi[13]) & 0xFFFFu, c = uint32_t(s.vi[14]) & 0xFFFFu, M = N + (N & 1u);
        const __m128 nevoa = qw(D, 1014), k = todos(nevoa, 2), um = _mm_set1_ps(1.0f), teto = _mm_set1_ps(255.0f);
        const __m128 centro = mais(hFin(_mm_loadu_ps(s.vf[2])), _mm_setzero_ps()), minimo = todos(hFin(_mm_loadu_ps(s.vf[2])), 3), menos = _mm_sub_ps(todos(centro, 3), vezes(todos(nevoa, 3), k)), fundo = mais(_mm_setzero_ps(), todos(hFin(_mm_loadu_ps(s.vf[31])), 2));
        const __m128 quarta[2] = {_mm_set1_ps(nove), _mm_set1_ps(s.vf[10][3])};
        const auto fumaca = [&](__m128 p) { return mais(_mm_max_ps(_mm_min_ps(mais(menos, vezes(todos(p, 3), k)), teto), minimo), todos(p, 2)); };
        MalhaC::etiqueta(D, c, N, 1018u);
        for (const uint32_t t : {a, c})
            for (uint32_t parte = 0; MalhaL::anotando && parte < 3u; ++parte)
            {
                uint64_t &bits = sobra[qual(t)][parte];
                bits = bits >> M << M;
                if (base == kTira && (N & 1u) && MalhaL::solta(kTira + 4u * N + (parte + 1u) % 3u, parte != 0u ? 2u : 0u))
                    bits |= uint64_t(1) << N;
            }
        float *const primeiro = D + 4u * c, *const outro = D + 4u * a;
        const float *v = D + 4u * base;
        for (uint32_t i = 0; i < M; ++i, v += 16)
        {
            const __m128 p = hFin(_mm_loadu_ps(v)), Q = hFin(_mm_div_ps(um, todos(p, 3)));
            const __m128 onde = hFtoi(_mm_blend_ps(mais(centro, vezes(_mm_blend_ps(p, fundo, 4), Q)), fumaca(p), 8), 16.0f), cor = hFtoi(qw(v, 2), 1.0f);
            float *const q = primeiro + 12u * i + 4u, *const r = outro + 12u * i + 4u;
            _mm_storeu_ps(q, _mm_blend_ps(vezes(_mm_blend_ps(hFin(_mm_loadu_ps(v + 4)), um, 4), Q), quarta[i & 1u], 8));
            _mm_storeu_ps(q + 4, cor); _mm_storeu_ps(q + 8, onde);
            _mm_storeu_ps(r + 4, cor); _mm_storeu_ps(r + 8, onde);
        }
        _mm_store_ss(&s.vf[15][3], fumaca(qw(D, base + 4u * M)));
        uint64_t t = entrega(cy + kC[7] + kC[8] * (M / 2u), 957u);
        t = entrega(t + kEntre, c);
        MalhaC::etiqueta(D, a, N, 956u);
        segundo(s, D, base, N, primeiro, outro, par, impar);
        const __m128 st = qw(D, base + 4u * M + 1u), x = qw(D, 963), y = qw(D, 964), z = qw(D, 965);
        nove = hS(mais(mais(z, vezes(x, todos(st, 2))), vezes(y, todos(st, 3))), 3);
        t = entrega(t + ciclosSegundo(N), 960u);
        t = entrega(t + kEntre, a);
        s.vi[12] = int32_t(c); s.vi[13] = int32_t(a); s.vi[14] = int32_t(b);
        return t;
    }
    template <class Entrega> Motivo desenhaDupla(VU1State &s, float *D, uint32_t top, uint32_t N, bool inicio, uint32_t maximo, uint64_t &total, Lote &l, Entrega &&entrega)
    {
        uint32_t marcas;
        l = testaF(s, D, top, N, marcas, false);
        const uint32_t G = (N + 3u) & ~3u;
        uint64_t cy = (inicio ? kC[0] : kC[1]) + 22u * (G / 4u) + 7u * N;
        if (const uint32_t resto = uint32_t(cy) + 200u * N; l == Lote::Cortado && cruzam(D, N, kCorteDupla.folga, maximo - resto) > maximo - resto) // with what the packets take
            return Orcamento;
        const auto reg = [&s](int r) { return hFin(_mm_loadu_ps(s.vf[r])); };
        const auto w = [&](uint32_t i) { const __m128 p = qw(D, top + 4u * i); return mais(mais(mais(todos(reg(31), 3), vezes(todos(reg(28), 3), todos(p, 0))), vezes(todos(reg(29), 3), todos(p, 1))), vezes(todos(reg(30), 3), todos(p, 2))); };
        const uint32_t par = (N + 1u) & ~1u, impar = N | 1u; // it works ahead of itself
        const __m128 wPar = w(par), wImpar = impar < N ? _mm_set1_ps(tw[impar]) : w(impar);
        if (inicio)
            hIs(D, 1023, 1, kDupla);
        deixa(kVariante[0], D, top, G);
        deixaTestada(D, top, N);
        s.clip = marcas;
        s.vf[15][3] = par15;
        float nove = D[4u * 977u + 3u];
        if (l == Lote::Desenhado)
        {
            uint32_t base = top, resta = N;
            if (N > kCabem) { cy = leva(s, D, base, kCabem, wPar, wImpar, nove, cy + kC[9], entrega) + kC[10]; base += 4u * (kCabem - 2u); resta = N - (kCabem - 2u); }
            total = leva(s, D, base, resta, wPar, wImpar, nove, cy + (N > kCabem ? 0u : kC[11]), entrega) + 7u;
            return Tomado;
        }
        total = l == Lote::Descartado ? cy : cortaDupla(s, D, top, N, cy, marcas, nove, entrega);
        return Tomado;
    }
    // As MalhaS::corta(), into the strip.
    template <class Entrega> uint64_t cortaDupla(VU1State &s, float *D, uint32_t top, uint32_t N, uint64_t cy, uint32_t marcas, float nove, Entrega &&entrega) const
    {
        const __m128 c21 = qw(D, 1021), c22 = qw(D, 1022), k1 = _mm_setr_ps(hS(c21, 1), hS(c22, 1), hS(c22, 2), 1.0f), k0 = _mm_setr_ps(0.0f, 0.0f, hS(c21, 2), 0.0f), zero = _mm_setzero_ps(), corte = _mm_set1_ps(2048.0f);
        const auto vertice = [&](uint32_t i) { return hFin(_mm_loadu_ps(D + 4u * (top + 4u * i))); };
        const auto dado = [&](uint32_t i, uint32_t q) { return _mm_loadu_ps(D + 4u * (top + 4u * i + q)); };
        uint32_t t = 2, n = 0;
        std::memset(sobra, 0, sizeof sobra);
        const auto poe = [&](__m128 p, __m128 st, __m128 c) { float *const q = D + 4u * (kTira + 4u * n++); _mm_storeu_ps(q, p); _mm_storeu_ps(q + 4, st); _mm_storeu_ps(q + 8, c); if (MalhaL::anotando) MalhaL::anota(kTira + 4u * (n - 1u), 7u, 0u, 0u); };
        MalhaL::Resto z14{s.vf[14][2], !MalhaL::catorze};
        for (bool acabou = false; !acabou;)
        {
            bool emTira = false, cheio = false;
            n = 0;
            cy += kC[2];
            marcas = marcas << 18 | uint32_t(sai[t - 2u]) << 12 | uint32_t(sai[t - 1u]) << 6 | sai[t];
            const uint32_t r = (uint32_t(s.vi[14]) & 0xFFFFu) + kCorteDupla.rascunho;
            MalhaL::cantos(D, r);
            __m128 v0 = vertice(t - 2u), v1 = vertice(t - 1u), v2 = vertice(t);
            do
            {
                MalhaL::grava(D, r + 1u, v2); MalhaL::grava(D, r + 3u, v0);
                if ((marcas & 0x3FFFFu) == 0u)
                {
                    cy += emTira ? 16u : 29u;
                    if (!emTira)
                    {
                        poe(_mm_blend_ps(v0, corte, 4), dado(t - 2u, 1), dado(t - 2u, 2));
                        poe(_mm_blend_ps(v1, corte, 4), dado(t - 1u, 1), dado(t - 1u, 2));
                    }
                    v2 = _mm_blend_ps(v2, zero, 4);
                    poe(v2, dado(t, 1), dado(t, 2));
                    emTira = true;
                }
                else
                {
                    MalhaL::Ponto p[MalhaL::kPontos];
                    uint32_t m = 0;
                    p[0] = {v0, _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f)}; p[1] = {v1, _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f)}; p[2] = {v2, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f)};
                    uint32_t rascunho = r + 5u;
                    cy += MalhaL::planos<true>(D, rascunho, z14, 0.0f, p, m, marcas) + (m == 0u ? kC[3] : kC[4] + kC[5] * m - (m - 3u) / 2u * 2u);
                    if (m != 0u)
                    {
                        const auto mistura = [&](const MalhaL::Ponto &g, uint32_t q) { return mais(mais(vezes(hFin(dado(t - 2u, q)), todos(g.pesos, 1)), vezes(hFin(dado(t - 1u, q)), todos(g.pesos, 2))), vezes(hFin(dado(t, q)), todos(g.pesos, 3))); };
                        for (uint32_t k = 0; k < m; ++k) // first, last, second, last but one...
                        {
                            const MalhaL::Ponto &g = p[k & 1u ? m - 1u - (k >> 1) : k >> 1];
                            poe(k < 2u ? _mm_blend_ps(g.pos, corte, 4) : g.pos, mistura(g, 1), mistura(g, 2));
                        }
                        nove = hS(dado(t - 2u, 2), 3); s.vf[10][3] = hS(dado(t - 1u, 2), 3);
                    }
                    emTira = false;
                }
                ++t;
                v0 = mais(v1, zero); v1 = mais(v2, zero); v2 = mais(vertice(t), zero);
                cheio = n >= kCorteDupla.cheio;
                acabou = t == N;
                marcas = marcas << 6 | sai[t - 2u];
                cy += 2u;
                if (!cheio) { marcas = marcas << 12 | uint32_t(sai[t - 1u]) << 6 | (acabou ? MalhaL::lado(qw(D, top + 4u * N), k1, k0) : sai[t]); cy += 2u; }
            } while (!cheio && !acabou);
            std::memcpy(&s.vf[15][3], D + 4u * (top + 4u * (t + 1u)) + 3u, 4);
            cy += kC[6];
            if (n < 3u)
                break;
            cy = leva(s, D, kTira, n, todos(v0, 3), todos(v1, 3), nove, cy + 2u, entrega) + (acabou ? kC[12] : kC[13]);
        }
        s.clip = marcas & 0xFFFFFFu;
        if (!z14.herdado) MalhaL::poeCatorze(s, &z14.z);
        return cy;
    }

    // ---- What is kept, for PS2X_VU_HLE_VERIFY ----
    static inline thread_local bool quinze = true; // the lots before this one left in vf15.w what the original does
    static bool ficaVf(int r, int c) { return r == 15 && c == 3 ? quinze : MalhaC::ficaVf(r, c); }
    static constexpr bool ficaVi(int r) { return MalhaC::ficaVi(r); }
    // All of the memory. `doLote`: what the lot wrote whole.
    static bool fica(const Variante &v, const VU1State &s, uint32_t top, uint32_t N, Lote l, uint32_t q, uint32_t c, bool &doLote)
    {
        if (const uint32_t y = uint32_t(s.vi[12]) & 0xFFFFu; v.testada != 0u && (y == v.testada || y == kLista)) // as MalhaS::fica()
        {
            doLote = q >= top && q < top + 4u * N && ((q - top) & 3u) != 3u && (((q - top) & 3u) != 1u || (v.move != 0u && c < 2u));
            for (const uint32_t b : {v.tampao[1], v.tampao[0]})
                if (const uint32_t o = q - b; q >= b && q < 976u)
                {
                    if (l == Lote::Cortado)
                        return !(doLote = MalhaL::solta(q, c));
                    doLote = l == Lote::Desenhado && b == (uint32_t(s.vi[13]) & 0xFFFFu) && o <= 3u * N;
                    return true;
                }
            return true;
        }
        const auto vi = [&s](int r) { return uint32_t(s.vi[r]) & 0xFFFFu; };
        const auto dela = [&](int r) { return vi(r) == kTampaoDupla[1] || vi(r) == kTampaoDupla[2]; };
        if (v.duas && (dela(13) || dela(14))) // two of the three buffers are not those of the exit without the test
        {
            const uint32_t R = N > kCabem ? N - (kCabem - 2u) : N;
            const auto ate = [&](int r, uint32_t M) { return q >= vi(r) && q <= vi(r) + 3u * M; };
            doLote = (q >= top && q < top + 4u * N && ((q - top) & 3u) != 3u && (((q - top) & 3u) != 1u || c < 2u)) ||
                     (l == Lote::Desenhado && (ate(12, R + (R & 1u)) || ate(13, N > kCabem ? std::max(R, kCabem) : R) || (N > kCabem && ate(14, kCabem))));
            if (l == Lote::Cortado)
                for (const uint32_t b : kTampaoDupla)
                    if (q >= b && q < b + 115u && (MalhaL::solta(q, c) || alheia(b, q - b, c))) // the packets passed over it
                        return !(doLote = true);
            return true;
        }
        const auto pacote = [&](int r, uint32_t M) { const uint32_t b = uint32_t(s.vi[r]) & 0xFFFFu; return q >= b && q <= b + 3u * M; };
        doLote = (q >= top && q < top + 4u * N && (((q - top) & 3u) == 2u || (v.move != 0u && ((q - top) & 3u) == 1u && c < 2u))) ||
                 (v.duas ? pacote(12, N + (N & 1u)) || pacote(13, N) : pacote(13, N));
        const uint32_t o = q - (uint32_t(s.vi[v.duas ? 12 : 13]) & 0xFFFFu); // in the packet with the first texture coordinates
        return quinze || c != 3u || o >= 3u * N + 3u || o % 6u != 1u;
    }

    // `kick`, `ciclo` and what comes back: as in MalhaC.
    template <class Kick> Motivo desenha(int f, VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint32_t maximo, uint64_t &ciclo, Lote &l, Kick &&kick)
    {
        const Variante &v = kVariante[f];
        float *const D = reinterpret_cast<float *>(mem);
        if (const Motivo m = cobre(v, s, D, top, N); m != Tomado)
            return m;
        const bool inicio = s.pc == 0u;
        VU1State antes;
        if (inicio && testada) antes = s;
        if (inicio)
        {
            MalhaS::prepara(s, D);
            for (uint32_t k = 0; k < v.quantos; ++k) s.vi[15u - v.quantos + k] = int32_t(v.tampao[k]);
            if (testada && v.duas) { s.vi[13] = int32_t(kTampaoDupla[1]); s.vi[14] = int32_t(kTampaoDupla[2]); }
            s.vi[15] = int32_t(v.ficha);
            s.pc = v.volta;
            if (!testada) hIs(D, 1023, 1, simples ? kSimples : v.saida);
        }
        if (testada)
        {
            uint64_t total = 0;
            const auto entrega = [&](uint64_t t, uint32_t q) { return kick(ciclo + t, q) - ciclo; };
            const Motivo m = v.duas ? desenhaDupla(s, D, top, N, inicio, maximo, total, l, entrega) : desenhaTestada(f, s, D, top, N, inicio, maximo, total, l, entrega);
            if (m == Tomado) ciclo += total;
            else if (inicio) s = antes;
            return m;
        }
        const uint32_t G = (N + 3u) & ~3u, a = uint32_t(s.vi[12]) & 0xFFFFu, b = uint32_t(s.vi[13]) & 0xFFFFu, c = uint32_t(s.vi[14]) & 0xFFFFu;
        if (simples)
        {
            // What the colours left in the registers: the fourth word of the texture coordinates.
            const float *const adiante = D + 4u * (top + 4u * G + 2u) + 3u;
            const __m128 par = _mm_cvtepi32_ps(_mm_castps_si128(_mm_load_ss(adiante + 48))), impar = _mm_load_ss(adiante);
            deixa(v, D, top, G);
            MalhaC::etiqueta(D, c, N, 1018u);
            escreveSimples(s, D, top, N, D + 4u * c, par, impar);
            MalhaL::poeCatorze(s, D + 4u * (top + 4u * (N | 1u) + 2u) + 2u); // read ahead, and maybe from the packet
            s.vf[15][3] = 0.0f;
            s.vi[12] = int32_t(kSimples); s.vi[13] = int32_t(c); s.vi[14] = int32_t(b);
            ciclo = kick(ciclo + ciclosSimples(N, inicio), c) + kDepois;
            return Tomado;
        }
        if (acesa)
        {
            const float *const adiante = D + 4u * (top + 4u * G + 2u) + 3u;
            const __m128 par = _mm_load_ss(adiante + 48), impar = _mm_min_ss(hNorm(_mm_load_ss(adiante)), _mm_set_ss(255.0f)); // as in MalhaC
            acende(s, D, top, N, G);
            const Projecao m(s, D);
            MalhaC::etiqueta(D, c, N, 1018u);
            escreve(s, m, D, top, N, D + 4u * c, nullptr, par, impar);
            MalhaL::poeCatorze(s, D + 4u * (top + 4u * (N | 1u) + 2u) + 2u);
            _mm_store_ss(&s.vf[15][3], par);
            s.vi[12] = int32_t(v.saida); s.vi[13] = int32_t(c); s.vi[14] = int32_t(b);
            ciclo = kick(ciclo + ciclos(f, N, inicio) + ciclosLuz(N), c) + kDepois;
            return Tomado;
        }
        const __m128 par = _mm_load_ss(&s.vf[15][3]), impar = vezes(_mm_cvtepi32_ps(_mm_castps_si128(_mm_load_ss(D + 4u * (top + 4u * G + 2u) + 3u))), todos(qw(D, 1019), 3));
        deixa(v, D, top, G);
        const Projecao m(s, D);
        MalhaC::etiqueta(D, c, N, 1018u);
        const uint64_t t = ciclo + ciclos(f, N, inicio);
        if (!v.duas)
        {
            escreve(s, m, D, top, N, D + 4u * c, nullptr, par, impar);
            MalhaL::poeCatorze(s, D + 4u * (top + 4u * (N | 1u) + 2u) + 2u); // read ahead, and maybe from the packet
            s.vi[12] = int32_t(v.saida); s.vi[13] = int32_t(c); s.vi[14] = int32_t(b);
            ciclo = kick(t, c) + kDepois;
            return Tomado;
        }
        const uint32_t M = N + (N & 1u); // in pairs
        float *const primeiro = D + 4u * c, *const outro = D + 4u * a;
        escreve(s, m, D, top, M, primeiro, outro, par, impar);
        MalhaL::poeCatorze(s, D + 4u * (top + 4u * (M + 1u) + 2u) + 2u); // read ahead, and maybe from the packet
        const __m128 p = qw(D, top + 4u * M), seguinte = m.nevoa(m.w(todos(p, 0), todos(p, 1), todos(p, 2)));
        uint64_t u = kick(t, 957u);
        u = kick(u + kEntre, c);
        MalhaC::etiqueta(D, a, N, 956u);
        segundo(s, D, top, N, primeiro, outro, seguinte, _mm_load_ss(primeiro + 12u * M + 3u));
        u = kick(u + ciclosSegundo(N), 960u);
        u = kick(u + kEntre, a);
        s.vi[12] = int32_t(c); s.vi[13] = int32_t(a); s.vi[14] = int32_t(b);
        ciclo = u + kDepois;
        return Tomado;
    }
};

// The unlit meshes (L) with lights after all: those of MalhaC on a mesh without bones, and then the exit of MalhaL with the test
// against the screen volume (1023.x = 10 or 11). INPUT, OUTPUT and WHAT IS KEPT: as in both. A list of lights that MalhaC does
// not take, or a vertex that is not a finite number, is left to the translated program.
struct MalhaD : MalhaC
{
    MalhaL folha;

    template <class Entrega> Lote desenha(VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint32_t maximo, uint64_t &total, Entrega &&entrega)
    {
        total = 0;
        float *const D = reinterpret_cast<float *>(mem);
        const bool inicio = s.pc == 0u;
        if (MalhaL::naTela(s, D) || MalhaL::emLista(s, D) || (inicio && !folha.prepara(s, D)))
            return Lote::Fora;
        const VU1State &e = inicio ? folha.comeco : s;
        const uint32_t G = (N + 3u) & ~3u, M = N + (N & 1u);
        if (!MalhaL::cobre(e, D, top, N, inicio, true) || !lista(D) || !rigida(D, top, N, G))
            return Lote::Fora;
        const uint64_t cy = (inicio ? MalhaL::kPreparo : 0u) + 28u + 18u * (G / 4u) + dasLuzes(N);
        const Lote l = folha.transforma(e, D, top, M);
        if (const uint32_t resto = uint32_t(cy + MalhaL::ciclos(l, N)) + 100u; l == Lote::Cortado && folha.cruzam(D, N, maximo - resto) > maximo - resto)
            return l;
        if (inicio)
            folha.comeca(s, D);
        separa(D, top, N, G, 4u);
        ilumina(s, D, N, G);
        deixaRigida(D, top, G);
        MalhaL::poeCatorze(s, D + 4u * (top + 4u * G + 10u) + 2u);
        _mm_store_ss(&s.vf[10][3], _mm_sub_ss(zero(), hFin(_mm_load_ss(D + 4u * 979u + 3u))));
        MalhaL::quinzeSua = true;
        total = folha.template aceito<true>(l, MalhaL::kCorte, s, D, top, N, cy, entrega);
        if (l == Lote::Desenhado) // as in MalhaL
        {
            const float z = hS(hFtoi(qw(D, top + 4u * ((N & ~1u) - 1u) + 2u), 1.0f), 2);
            MalhaL::poeCatorze(s, &z);
        }
        return l;
    }
};

// Triangles that are already on the screen (the four programs that end at 0x158 and wait at 0x168), in plain C++.
//
// INPUT
//   q1017 what to add to x and y, q1018 GIF tag, q1019 colour scale
//   vertices       3 N (ITOP counts triangles) of 4 qwords from TOP: position in pixels, (s, t, q), colour, not read
// OUTPUT
//   one packet at TOP + 192: for each triangle a tag, then (s q, t q, q), colour, (x, y, z, fog) per vertex; a last tag of no
//   vertices ends it. The fog is vi14, that a first run sets
// WHAT IS KEPT
//   all of VU memory: the fourth word of the texture coordinates and three of the last tag are not written, and go out as they were
//   vf28, vf29.x and .y, vf31 and vf10.w, that it writes; vf7.w, vf14.z and vf15.w, that it does not; vi1, vi10..14; pc, the clip
//   flags (not written)
// WHAT IS NOT KEPT (other registers, flags) keeps the value it had before the lot.
struct MalhaN
{
    static constexpr uint32_t kVolta = 0x168u, kMax = 16u, kSaida = 192u;
    static __m128 todos(__m128 v, int c) { return MalhaL::todos(v, c); }

    template <class Kick> static Motivo desenha(VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint64_t &ciclo, Kick &&kick)
    {
        float *const D = reinterpret_cast<float *>(mem);
        const bool inicio = s.pc == 0u;
        if (N < 1u || N > kMax || top + kSaida + 10u * N > 1016u)
            return Vertices;
        if (hW(D, 1018, 1) >> 26 != 0xCu)
            return Opcoes;
        const uint32_t saida = top + kSaida, nevoa = inicio ? 4080u : uint32_t(s.vi[14]) & 0xFFFFu, tres = 3u, fim = 0x8000u;
        const int32_t w = int32_t(int16_t(nevoa));
        const __m128 cores = _mm_loadu_ps(D + 4u * 1019u), escala = hFin(cores), desloca = _mm_blend_ps(MalhaL::qw(D, 1017), _mm_setzero_ps(), 12);
        __m128 modelo = _mm_loadu_ps(D + 4u * 1018u);
        modelo = _mm_blend_ps(modelo, _mm_castsi128_ps(_mm_cvtsi32_si128(int(tres))), 1);
        const float *v = D + 4u * top;
        float *q = D + 4u * saida;
        for (uint32_t i = 0; i < N; ++i, v += 48, q += 40)
        {
            _mm_storeu_ps(q, modelo);
            for (uint32_t k = 0; k < 3u; ++k)
            {
                const float *const p = v + 16u * k;
                float *const o = q + 12u * k + 4u;
                const __m128 st = _mm_loadu_ps(p + 4), f = hFin(st), xyz = hFin(_mm_loadu_ps(p));
                const __m128 stq = _mm_blend_ps(_mm_mul_ps(f, todos(f, 2)), st, 4);
                _mm_storel_pi(reinterpret_cast<__m64 *>(o), stq);
                std::memcpy(o + 2, p + 6, 4);
                _mm_storeu_ps(o + 4, hFtoi(_mm_mul_ps(hFin(_mm_loadu_ps(p + 8)), escala), 1.0f));
                _mm_storeu_ps(o + 8, _mm_blend_ps(hFtoi(_mm_blend_ps(_mm_add_ps(xyz, desloca), xyz, 4), 16.0f), _mm_castsi128_ps(_mm_set1_epi32(w)), 8));
            }
        }
        std::memcpy(q, &fim, 4);
        MalhaL::limpa(saida, 10u * N);
        hIs(D, 1023, 3, saida);
        _mm_storeu_ps(s.vf[28], cores); _mm_storeu_ps(s.vf[31], modelo);
        std::memcpy(s.vf[29], D + 4u * 1017u, 8);
        std::memcpy(&s.vf[10][3], &w, 4);
        s.vi[1] = 0x8000; s.vi[10] = int32_t(top + 12u * N); s.vi[11] = int32_t(saida + 10u * N); s.vi[12] = 0; s.vi[13] = int32_t(saida); s.vi[14] = int32_t(nevoa);
        s.pc = kVolta;
        ciclo = kick(ciclo + (inicio ? 18u : 19u) + 27u * N, saida) + 3u;
        return Tomado;
    }

    // ---- What is kept, for PS2X_VU_HLE_VERIFY ----
    static constexpr bool ficaVf(int r, int c) { return r == 0 || r == 28 || r == 31 || (r == 29 && c < 2) || ((r == 7 || r == 10) && c == 3); }
    static constexpr bool ficaVi(int r) { return r < 2 || (r >= 10 && r < 15); }
    static bool fica(uint32_t top, uint32_t N, uint32_t q, uint32_t c, bool &doLote)
    {
        const uint32_t o = q - (top + kSaida);
        doLote = (q >= top + kSaida && (o < 10u * N ? o % 10u % 3u != 1u || c != 3u : o == 10u * N && c == 0u)) || (q == 1023u && c == 3u);
        return true;
    }
};

// Lit passes over the meshes of the rooms (the programs P1..P4), in plain C++. The four share everything but where the
// colour and the texture coordinates come from:
//   P1  one colour for the lot (vf10); texture coordinates: the position in the space of a light, x, y and z
//   P2  how much the normal faces the light (vf10..12.z), up to q1019; the same texture coordinates
//   P3  the colour of the vertex, up to q1019; its own texture coordinates
//   P4  the position in the space of a light, as a ramp along x/z, up to q1019; its own x and y as texture coordinates
// Two materials (1023.x). 10: test against the screen volume, faces culled in clip space, fog, triangles
// cut by the six planes. 8: no test and no fog; faces culled on the screen.
//
// INPUT
//   vf2, 3, 1, 4   matrix by columns X, Y, Z, translation; vf4.z: depth per 1/w
//   vf5            screen centre
//   vf6..9         space of the light by columns (not in P3); I the most fog in P1 (255 in the others)
//   q1014 fog slope and distance, q1018 GIF tag, q1019 colour limits, q1021/q1022 screen volume, q1023.z faces to drop
//   vertices       N of 4 qwords from TOP: position, (s, t), colour as integers, normal as integers
// OUTPUT
//   one PACKED packet: tag, then the texture coordinates over w, colour, (x, y, z, fog | no-draw bit) per vertex
//   a lot that is cut: as many as it takes, closed at 56 vertices or more; none if nothing is left
// WHAT IS KEPT
//   all of VU memory, word by word: the mesh is left transformed (position, no-draw word, light space, normals)
//   the registers of INPUT, which only a first run writes, vi1..4 (the output buffers), pc, the clip flags
//   vf10.w, where P3 leaves the fog of its last vertex, or the alpha of the first: the unlit meshes send it out as the
//   fourth word of their texture coordinates, which the GS ignores
//   vf14.z and vf15.w, which other programs read: the near plane of MalhaL, and the fourth word of MalhaF. See ficam()
// WHAT IS NOT KEPT (other registers, other flags) keeps the value it had before the lot.
struct MalhaP
{
    static constexpr uint32_t kMax = 64u; // vertices
    struct Variante
    {
        uint16_t limpo, fora, cortado, simples; // pc after a whole lot, a discarded one, a cut one, one of material 8
        uint8_t um;                             // the register whose x is 1.0, or 0
        uint8_t desenho[2], descarte[2], corte8[2]; // cycles: per vertex, and the rest
        uint8_t triangulo, tira, leque[2];      // cycles of a cut lot: three vertices, one more, one of a polygon (the first two, the rest)
        uint8_t fica[14];                       // what is kept of vf0..13: bit c for word c
    };
    static constexpr Variante kVariante[4] = {
        {0x0dc0u, 0x2208u, 0x10f0u, 0x0ac8u, 11u, {34u, 64u}, {20u, 47u}, {21u, 58u}, 32u, 18u, {34u, 28u}, {15, 15, 11, 11, 15, 7, 7, 15, 7, 7, 15, 1, 0, 0}},
        {0x0e88u, 0x2308u, 0x11e8u, 0x0b78u, 13u, {40u, 74u}, {25u, 58u}, {26u, 70u}, 36u, 18u, {34u, 28u}, {15, 15, 11, 11, 15, 7, 7, 15, 7, 7, 12, 4, 4, 1}},
        {0x18c0u, 0x2d40u, 0x1c20u, 0x15b0u, 6u, {35u, 96u}, {20u, 82u}, {21u, 94u}, 36u, 18u, {34u, 28u}, {15, 15, 11, 11, 15, 7, 1, 8, 0, 0, 8, 0, 0, 0}},
        {0x0c70u, 0x22c0u, 0x1080u, 0x0930u, 0u, {32u, 62u}, {15u, 40u}, {26u, 49u}, 64u, 32u, {41u, 41u}, {15, 15, 11, 11, 15, 7, 7, 15, 7, 7, 15, 0, 0, 0}}};
    static constexpr uint64_t kDepois = 3; // cycles after the XGKICK
    static constexpr uint8_t kPreparo[4] = {16u, 17u, 16u, 16u}; // cycles of the setup of a first run

    // The first run of a mesh: what the setup leaves in the registers of INPUT.
    static void prepara(int p, VU1State &s, const float *D)
    {
        const auto copia = [&](int r, int c, uint32_t q, int de, size_t n) { std::memcpy(&s.vf[r][c], D + 4u * q + uint32_t(de), 4u * n); };
        preparaTela(s, D, {2, 3, 1, 4}, 5);
        s.vf[1][2] = 0.0f;
        if (kVariante[p].um != 0u) s.vf[kVariante[p].um][0] = 1.0f;
        if (p != 2) for (uint32_t c = 0; c < 4u; ++c) copia(6 + int(c), 0, 956u + c, 0, 3);
        if (p == 0) s.i = 0.5f;
        if (p == 1) _mm_store_ss(&s.vf[7][3], _mm_mul_ss(hFin(_mm_load_ss(D + 4u * 1008u + 3u)), _mm_set_ss(0.5f)));
        if (p == 0 || p == 3) copia(10, 0, 960u, 0, 4);
        if (p == 1) { copia(10, 2, 960u, 2, 1); copia(11, 2, 961u, 2, 1); copia(12, 2, 962u, 2, 1); }
        s.vi[2] = 512; s.vi[3] = 725; s.vi[4] = int32_t(0xFFFF8000u);
        s.pc = kVariante[p].fora;
    }
    static uint64_t ciclos(const uint8_t (&c)[2], uint32_t N) { return uint64_t(c[0]) * N + c[1]; }

    // Four zeros before the first vertex: the strip starts from there.
    alignas(16) float bx[kMax + 8] = {}, by[kMax + 8] = {}, bw[kMax + 8] = {};
    float *const x = bx + 4, *const y = by + 4, *const w = bw + 4;
    alignas(16) float lx[kMax], ly[kMax], lz[kMax]; // position in the space of the light
    uint8_t sai[kMax + 4];                          // cut lots: the planes that each vertex is outside of, as in the clip flags
    bool quinze = true;                             // the lot wrote vf15.w
    alignas(16) float pronto[12 * kMax];            // cut lots: the three qwords of the packet per vertex, with its fog

    static __m128 todos(__m128 v, int c) { return MalhaL::todos(v, c); }
    static __m128 qw(const float *D, uint32_t a) { return MalhaL::qw(D, a); }
    static __m128 reg(const VU1State &s, int r) { return hFin(_mm_loadu_ps(s.vf[r])); }
    static __m128 mais(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
    static __m128 vezes(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
    static __m128 zero() { return _mm_setzero_ps(); }

    // Lots that this code covers. Nothing is written before that.
    static bool cobre(int p, const VU1State &s, const float *D, uint32_t top, uint32_t N)
    {
        const Variante &v = kVariante[p];
        const auto vi = [&s](int r) { return uint32_t(s.vi[r]) & 0xFFFFu; };
        const auto meia = [D](uint32_t q, int c) { return hW(D, q, c) & 0xFFFFu; };
        const auto saida = [](uint32_t b) { return b == 512u || b == 725u; };
        const bool simples = meia(1023u, 0) == 8u;
        if ((s.pc != v.limpo && s.pc != v.fora && s.pc != v.cortado && s.pc != v.simples) || N < 3u || N > kMax || top + 4u * N > 512u)
            return false;
        return (simples || meia(1023u, 0) == 10u) && meia(1023u, 2) == 0u && vi(4) == 0x8000u && saida(vi(2)) && saida(vi(depoisDeEnviar(v, s.pc) ? 1 : 3)) && hW(D, 1018, 1) >> 26 == 0xCu &&
               (p != 2 || (meia(980u, 3) == 0u && (hW(D, 1020, 3) & 0x7FFFFFFFu) == 0u)) && // P3: no lights, vertices not blended
               (v.um == 0u || s.vf[v.um][0] == 1.0f) && (!simples || s.vf[1][2] == 0.0f);
    }
    // The lot asks for material 8, or comes from its exit.
    static bool material8(int p, const VU1State &s, const float *D) { return s.pc == kVariante[p].simples || (hW(D, 1023, 0) & 0xFFFFu) == 8u; }
    // These two exits leave the buffer that was sent in vi1, and the next lot takes it from there.
    static bool depoisDeEnviar(const Variante &v, uint32_t pc) { return pc == v.limpo || pc == v.simples; }

    // Clip-space positions. With `testa`, where the strip is: all of it outside one plane, all of it inside, or cut.
    Lote transforma(const VU1State &s, const float *D, uint32_t top, uint32_t N, bool testa)
    {
        const __m128 mx = reg(s, 2), my = reg(s, 3), mz = reg(s, 1), mt = mais(reg(s, 4), zero());
        const __m128 xx = todos(mx, 0), xy = todos(mx, 1), xw = todos(mx, 3), yx = todos(my, 0), yy = todos(my, 1), yw = todos(my, 3);
        const __m128 zx = todos(mz, 0), zy = todos(mz, 1), zw = todos(mz, 3), tx = todos(mt, 0), ty = todos(mt, 1), tw = todos(mt, 3);
        const Planos planos(D);
        __m128 dentro[6], fora[6];
        for (int k = 0; k < 6; ++k) { dentro[k] = _mm_castsi128_ps(_mm_set1_epi32(-1)); fora[k] = zero(); }
        const float *const p = D + 4u * top;
        for (uint32_t i = 0; i < N; i += 4)
        {
            const auto vertice = [&](uint32_t k) { return hFin(_mm_loadu_ps(p + 16u * std::min(i + k, N - 1u))); };
            __m128 a = vertice(0), b = vertice(1), c = vertice(2), d = vertice(3);
            _MM_TRANSPOSE4_PS(a, b, c, d);
            const auto linha = [&](__m128 cx, __m128 cy, __m128 cz, __m128 ct) { return mais(mais(mais(ct, vezes(cx, a)), vezes(cy, b)), vezes(cz, c)); };
            const __m128 X = linha(xx, yx, zx, tx), Y = linha(xy, yy, zy, ty), W = linha(xw, yw, zw, tw);
            _mm_store_ps(x + i, X); _mm_store_ps(y + i, Y); _mm_store_ps(w + i, W);
            if (!testa)
                continue;
            __m128 f[6];
            planos.testa(X, Y, W, f);
            for (int k = 0; k < 6; ++k) { dentro[k] = _mm_and_ps(dentro[k], f[k]); fora[k] = _mm_or_ps(fora[k], f[k]); }
        }
        if (!testa)
            return Lote::Desenhado;
        __m128 algum = zero();
        for (int k = 0; k < 6; ++k)
        {
            if (_mm_movemask_ps(dentro[k]) == 15) return Lote::Descartado;
            algum = _mm_or_ps(algum, fora[k]);
        }
        return _mm_movemask_ps(algum) ? Lote::Cortado : Lote::Desenhado;
    }
    // The positions in the space of the light.
    void naLuz(const VU1State &s, const float *D, uint32_t top, uint32_t N)
    {
        const __m128 ux = reg(s, 6), uy = reg(s, 7), uz = reg(s, 8), ut = mais(reg(s, 9), zero());
        const float *const p = D + 4u * top;
        for (uint32_t i = 0; i < N; i += 4)
        {
            const auto vertice = [&](uint32_t k) { return hFin(_mm_loadu_ps(p + 16u * std::min(i + k, N - 1u))); };
            __m128 a = vertice(0), b = vertice(1), c = vertice(2), d = vertice(3);
            _MM_TRANSPOSE4_PS(a, b, c, d);
            const auto linha = [&](int k) { return mais(mais(mais(todos(ut, k), vezes(todos(ux, k), a)), vezes(todos(uy, k), b)), vezes(todos(uz, k), c)); };
            _mm_store_ps(lx + i, linha(0)); _mm_store_ps(ly + i, linha(1)); _mm_store_ps(lz + i, linha(2));
        }
    }
    struct Planos
    {
        __m128 kx, ky, kz, oz;
        explicit Planos(const float *D) : kx(todos(qw(D, 1021), 1)), ky(todos(qw(D, 1022), 1)), kz(todos(qw(D, 1022), 2)), oz(todos(qw(D, 1021), 2)) {}
        // Four vertices against each plane, in the order of the clip flags: +x -x +y -y +z -z.
        void testa(__m128 X, __m128 Y, __m128 W, __m128 (&f)[6]) const
        {
            const __m128 sinal = _mm_set1_ps(-0.0f), mais = _mm_andnot_ps(sinal, W), menos = _mm_or_ps(sinal, W);
            const __m128 px = _mm_mul_ps(X, kx), py = _mm_mul_ps(Y, ky), pz = _mm_add_ps(oz, _mm_mul_ps(kz, W));
            f[0] = _mm_cmpgt_ps(px, mais); f[1] = _mm_cmplt_ps(px, menos); f[2] = _mm_cmpgt_ps(py, mais);
            f[3] = _mm_cmplt_ps(py, menos); f[4] = _mm_cmpgt_ps(pz, mais); f[5] = _mm_cmplt_ps(pz, menos);
        }
    };
    static float *ensaio() { static thread_local float outra[4096]; return outra; } // where a triangle is cut to see what comes of it
    // As in MalhaL::cruzam(): `sai`, and the most cycles that the triangles can take, `folga` at least if they may not fit.
    static uint32_t teto(uint32_t algum) { return tetoDoTriangulo(algum & 32u ? algum & 16u ? 6u : 5u : uint32_t(std::popcount(algum)), 100u, 90u, 15u, 47u); }
    uint32_t cruzam(const float *D, uint32_t N, uint32_t folga)
    {
        const Planos planos(D);
        for (uint32_t i = 0; i < N; i += 4)
        {
            __m128 f[6];
            planos.testa(_mm_load_ps(x + i), _mm_load_ps(y + i), _mm_load_ps(w + i), f);
            __m128i t = _mm_setzero_si128();
            for (int k = 0; k < 6; ++k) t = _mm_or_si128(t, _mm_and_si128(_mm_castps_si128(f[k]), _mm_set1_epi32(1 << k)));
            t = _mm_packus_epi16(_mm_packs_epi32(t, t), t);
            const int v = _mm_cvtsi128_si32(t);
            std::memcpy(sai + i, &v, 4);
        }
        uint32_t t = 0;
        for (uint32_t i = 2; i < N; ++i)
            t += teto(sai[i - 2] | sai[i - 1] | sai[i]); // also when it is outside: that shows after some planes
        if (t <= folga)
            return t;
        // Again, for those that the near plane looks at: behind it, or cut by it, and these are tried out on other memory.
        const Escala escala(D);
        t = 0;
        for (uint32_t i = 2; i < N && t <= folga; ++i)
        {
            const uint32_t algum = sai[i - 2] | sai[i - 1] | sai[i];
            if ((algum & 32u) == 0u) { t += teto(algum); continue; }
            t += teto(0u);
            if ((sai[i - 2] & sai[i - 1] & sai[i] & 32u) != 0u) continue;
            uint32_t marcas = uint32_t(sai[i - 2]) << 12 | uint32_t(sai[i - 1]) << 6 | sai[i];
            Poligono g = triangulo(ensaio(), i, escala);
            t += uint32_t(cortaTriangulo<false>(ensaio(), g, marcas, nullptr));
            t += 47u * ((g.ate - g.de) / 2u);
        }
        return t;
    }
    // The clip flags: those of the last four vertices.
    uint32_t recorte(const float *D, uint32_t N) const
    {
        __m128 f[6];
        Planos(D).testa(_mm_loadu_ps(x + N - 4u), _mm_loadu_ps(y + N - 4u), _mm_loadu_ps(w + N - 4u), f);
        uint32_t clip = 0;
        for (uint32_t k = 0; k < 6u; ++k)
        {
            const uint32_t m = uint32_t(_mm_movemask_ps(f[k]));
            for (uint32_t i = N < 4u ? 1u : 0u; i < 4u; ++i)
                clip |= (m >> i & 1u) << (k + 6u * (3u - i));
        }
        return clip;
    }

    // The word that carries the no-draw bit (bit 15) of vertices i..i+3, by the sign of the triangle that each closes.
    // The strip turns at every vertex, and the sign lands in bit 7 of a counter that turns with it.
    static __m128i palavra(__m128 area) { return _mm_castps_si128(_mm_blendv_ps(_mm_castsi128_ps(_mm_setr_epi32(0xFF80, 0x7F80, 0xFF80, 0x7F80)), _mm_castsi128_ps(_mm_setr_epi32(0, 0x8000, 0, 0x8000)), area)); }

    // The mesh as the program leaves it. Material 8 leaves the positions alone.
    template <int P> void deixa(const VU1State &s, float *D, uint32_t top, uint32_t N, bool posicoes) const
    {
        const __m128 passo = _mm_set1_ps(0x1.020408p-7f), luz = _mm_setr_ps(s.vf[10][2], s.vf[11][2], s.vf[12][2], 0.0f), cor = reg(s, 10);
        const __m128 rx = todos(hFin(luz), 0), ry = todos(hFin(luz), 1), rz = todos(hFin(luz), 2);
        float *p = D + 4u * top;
        const auto tres = [](float *q, __m128 v) { _mm_storeu_ps(q, _mm_blend_ps(v, _mm_loadu_ps(q), 8)); }; // x, y and z
        for (uint32_t i = 0; i < N; i += 4)
        {
            __m128 a = zero(), b = a, c = a, d = a, e = a, f = a, g = a, h = a;
            if (posicoes)
            {
                a = _mm_load_ps(x + i); b = _mm_load_ps(y + i); d = _mm_load_ps(w + i);
                if constexpr (P != 3) // the triangle's area, in clip space: (v[i-2] x v[i-1]) . v[i], of x, y and w
                {
                    const __m128 ax = _mm_loadu_ps(x + i - 2), ay = _mm_loadu_ps(y + i - 2), aw = _mm_loadu_ps(w + i - 2), cx = _mm_loadu_ps(x + i - 1), cy = _mm_loadu_ps(y + i - 1), cw = _mm_loadu_ps(w + i - 1);
                    const __m128 nx = _mm_sub_ps(vezes(ay, cw), vezes(cy, aw)), ny = _mm_sub_ps(vezes(aw, cx), vezes(cw, ax)), nz = _mm_sub_ps(vezes(ax, cy), vezes(cx, ay));
                    c = _mm_castsi128_ps(palavra(mais(mais(vezes(nx, a), vezes(ny, b)), vezes(nz, d))));
                }
                _MM_TRANSPOSE4_PS(a, b, c, d);
            }
            if constexpr (P != 2)
            {
                e = _mm_load_ps(lx + i); f = _mm_load_ps(ly + i); g = _mm_load_ps(lz + i); h = _mm_set1_ps(1.0f);
                _MM_TRANSPOSE4_PS(e, f, g, h);
            }
            const __m128 posicao[4] = {a, b, c, d}, luzes[4] = {e, f, g, h};
            for (uint32_t k = 0; k < 4u && i + k < N; ++k, p += 16)
            {
                if (posicoes)
                    _mm_storeu_ps(p, posicao[k]);
                if constexpr (P == 3)
                    _mm_storeu_ps(p + 8, vezes(luzes[k], cor));
                if constexpr (P == 0 || P == 1)
                    tres(p + 4, luzes[k]);
                if constexpr (P == 1 || P == 2)
                {
                    const __m128 n = vezes(_mm_cvtepi32_ps(_mm_loadu_si128(reinterpret_cast<const __m128i *>(p + 12))), passo);
                    tres(p + 12, n);
                    if constexpr (P == 1)
                        _mm_storeu_ps(p + 8, vezes(_mm_max_ps(_mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), mais(mais(vezes(rx, todos(n, 0)), vezes(ry, todos(n, 1))), vezes(rz, todos(n, 2)))), _mm_set1_ps(255.0f)));
                    else
                        _mm_storeu_ps(p + 8, _mm_cvtepi32_ps(_mm_loadu_si128(reinterpret_cast<const __m128i *>(p + 8))));
                }
            }
        }
    }

    // The three qwords per vertex at `p`, from the mesh that deixa() left. With `corte` the no-draw bit is left out, and P4
    // takes the texture coordinates of the mesh, as the program does in the lots that it cuts.
    template <int P, bool corte = false> void escreve(const VU1State &s, const float *D, uint32_t top, uint32_t N, float *p, bool simples) const
    {
        const __m128 centro = mais(reg(s, 5), zero()), ox = todos(centro, 0), oy = todos(centro, 1), oz = todos(centro, 2), fundo = simples ? mais(todos(reg(s, 4), 2), zero()) : todos(reg(s, 4), 2);
        const __m128 nevoa = qw(D, 1014), fk = todos(nevoa, 2), f0 = vezes(todos(nevoa, 3), fk), maximo = P == 0 ? hFin(_mm_set1_ps(s.i)) : _mm_set1_ps(255.0f);
        const __m128 teto = vezes(qw(D, 1019), _mm_set1_ps(255.0f)), crua = _mm_loadu_ps(s.vf[10]), alfa = _mm_min_ps(todos(vezes(reg(s, 10), _mm_set1_ps(1.0f)), 3), todos(teto, 3));
        __m128 ultimoX = zero(), ultimoY = zero(), ladoX = zero(), ladoY = zero(); // material 8: last vertex and last edge on the screen
        const float *v = D + 4u * top;
        for (uint32_t i = 0; i < N; i += 4, v += 64, p += 48)
        {
            const __m128 X = _mm_load_ps(x + i), Y = _mm_load_ps(y + i), W = _mm_load_ps(w + i), Q = hFin(_mm_div_ps(_mm_set1_ps(1.0f), W));
            __m128 a = mais(ox, vezes(X, Q)), b = mais(oy, vezes(Y, Q)), c = mais(oz, vezes(fundo, Q)), d = zero();
            if (!simples)
            {
                __m128i F = _mm_castps_si128(hFtoi(_mm_min_ps(_mm_max_ps(_mm_sub_ps(vezes(W, fk), f0), zero()), maximo), 16.0f));
                if constexpr (P != 3 && !corte)
                {
                    const __m128 z01 = _mm_shuffle_ps(_mm_loadu_ps(v), _mm_loadu_ps(v + 16), _MM_SHUFFLE(2, 2, 2, 2)), z23 = _mm_shuffle_ps(_mm_loadu_ps(v + 32), _mm_loadu_ps(v + 48), _MM_SHUFFLE(2, 2, 2, 2));
                    F = _mm_or_si128(F, _mm_and_si128(_mm_castps_si128(_mm_shuffle_ps(z01, z23, _MM_SHUFFLE(2, 0, 2, 0))), _mm_set1_epi32(0x8000)));
                }
                d = _mm_castsi128_ps(corte ? F : metade(F));
            }
            else if constexpr (P != 3) // the triangle's area, by its last two edges
            {
                const auto antes = [](__m128 agora, __m128 ultimo) { return _mm_castsi128_ps(_mm_alignr_epi8(_mm_castps_si128(agora), _mm_castps_si128(ultimo), 12)); };
                const __m128 dx = _mm_sub_ps(a, antes(a, ultimoX)), dy = _mm_sub_ps(b, antes(b, ultimoY));
                d = _mm_castsi128_ps(metade(palavra(_mm_sub_ps(vezes(antes(dx, ladoX), dy), vezes(dx, antes(dy, ladoY))))));
                ultimoX = a; ultimoY = b; ladoX = dx; ladoY = dy;
            }
            a = hFtoi(a, 16.0f); b = hFtoi(b, 16.0f); c = hFtoi(c, 16.0f);
            _MM_TRANSPOSE4_PS(a, b, c, d);
            __m128 e, f, g, h = zero();
            if constexpr (P == 0 || P == 1) { e = vezes(_mm_load_ps(lx + i), Q); f = vezes(_mm_load_ps(ly + i), Q); g = vezes(_mm_load_ps(lz + i), Q); }
            else
            {
                const float *const t = P == 2 || corte ? v + 4 : v; // P4: the position, by now in clip space unless the material is 8
                const __m128 st01 = _mm_unpacklo_ps(_mm_loadu_ps(t), _mm_loadu_ps(t + 16)), st23 = _mm_unpacklo_ps(_mm_loadu_ps(t + 32), _mm_loadu_ps(t + 48));
                e = vezes(hFin(_mm_movelh_ps(st01, st23)), Q); f = vezes(hFin(_mm_movehl_ps(st23, st01)), Q); g = Q;
            }
            _MM_TRANSPOSE4_PS(e, f, g, h);
            __m128 cor[4] = {crua, crua, crua, crua};
            if constexpr (P == 1 || P == 2)
                for (int k = 0; k < 4; ++k) cor[k] = hFtoi(_mm_min_ps(_mm_loadu_ps(v + 16 * k + 8), teto), 1.0f);
            if constexpr (P == 3)
            {
                const __m128 tom = reg(s, 10), rampa = vezes(vezes(_mm_load_ps(lx + i), todos(tom, 0)), hFin(_mm_div_ps(_mm_set1_ps(1.0f), vezes(_mm_load_ps(lz + i), todos(tom, 2)))));
                const auto canal = [&](int k) { return hFtoi(_mm_max_ps(_mm_min_ps(rampa, todos(teto, k)), zero()), 1.0f); };
                cor[0] = canal(0); cor[1] = canal(1); cor[2] = canal(2); cor[3] = hFtoi(alfa, 1.0f);
                _MM_TRANSPOSE4_PS(cor[0], cor[1], cor[2], cor[3]);
            }
            // The fourth word of the texture coordinates is not written. Never past the last vertex.
            const __m128 st[4] = {e, f, g, h}, onde[4] = {a, b, c, d};
            for (uint32_t k = 0; k < 4u && i + k < N; ++k)
            {
                float *const q = p + 12u * k;
                _mm_storeu_ps(q, _mm_blend_ps(st[k], _mm_loadu_ps(q), 8)); _mm_storeu_ps(q + 4, cor[k]); _mm_storeu_ps(q + 8, onde[k]);
            }
        }
    }
    static __m128i metade(__m128i v) { return _mm_srai_epi32(_mm_slli_epi32(v, 16), 16); } // through a 16-bit register

    // ---- Lots that are cut ----
    // A polygon in memory, in place of its triangle: per vertex, the clip-space position as the planes see it, and in y, z
    // and w how much of the third, the second and the first vertex of the triangle it has.
    static constexpr uint32_t kRascunho = 950u;
    struct Poligono { uint32_t de, ate; }; // qwords
    // One plane. The polygon that is left starts two qwords before the old one. `marcas`: the clip flags, or null. `passo`:
    // the cycles of a vertex that stays.
    template <bool Anota> static uint64_t apara(float *D, Poligono &g, int eixo, bool menos, uint32_t passo, uint32_t *marcas, float *z14)
    {
        const auto fora = [eixo, menos](__m128 v, __m128 &d)
        {
            const __m128 f = hFin(v), c = eixo == 0 ? f : eixo == 1 ? todos(f, 1) : todos(f, 2), w = todos(f, 3);
            d = menos ? _mm_sub_ps(c, w) : mais(c, w);
            return ((_mm_movemask_ps(d) & 1) != 0) != menos;
        };
        uint32_t i = g.de, o = g.de - 2u;
        const auto grava = [&](__m128 v, __m128 pesos)
        {
            _mm_storeu_ps(D + 4u * o, v);
            float *const q = D + 4u * o + 4u;
            _mm_storeu_ps(q, _mm_blend_ps(pesos, _mm_loadu_ps(q), 1));
            o += 2u;
            if (marcas)
                *marcas = *marcas << 6 | hClip(hFin(v), hFin(v));
        };
        __m128 a = _mm_loadu_ps(D + 4u * g.ate - 8u), pa = _mm_loadu_ps(D + 4u * g.ate - 4u), da, db;
        bool antes = fora(a, da);
        uint64_t cy = 11u;
        while (true)
        {
            const __m128 b = _mm_loadu_ps(D + 4u * i), pb = _mm_loadu_ps(D + 4u * i + 4u);
            i += 2u;
            const bool agora = fora(b, db);
            cy += 11u;
            if (agora != antes)
            {
                const float d = _mm_cvtss_f32(_mm_sub_ss(db, da));
                const __m128 q = d == 0.0f ? _mm_set1_ps(std::signbit(d) ? -0x1.fffffep127f : 0x1.fffffep127f) : _mm_set1_ps(1.0f / d), ta = vezes(db, q), tb = vezes(da, q);
                if constexpr (Anota) if (eixo == 2) *z14 = _mm_cvtss_f32(ta);
                grava(_mm_sub_ps(vezes(hFin(a), todos(ta, 0)), vezes(hFin(b), todos(tb, 0))), _mm_sub_ps(vezes(hFin(pa), todos(ta, 0)), vezes(hFin(pb), todos(tb, 0))));
                cy += 23u;
            }
            if (!agora)
                grava(b, pb);
            cy += agora ? 2u : passo;
            a = b; pa = pb; da = db; antes = agora;
            if (i == g.ate)
            {
                cy += agora ? 0u : 2u;
                break;
            }
        }
        g = {g.de - 2u, o};
        return cy + (g.de == g.ate ? 2u : 4u);
    }
    // What takes a clip-space position to where the planes see it.
    struct Escala
    {
        __m128 k1, k0;
        explicit Escala(const float *D) : k1(_mm_set_ps(1.0f, hS(qw(D, 1022), 2), hS(qw(D, 1022), 1), hS(qw(D, 1021), 1))),
            k0(mais(_mm_set_ps(-0.0f, hS(qw(D, 1021), 2), -0.0f, -0.0f), _mm_setr_ps(-0.0f, -0.0f, 0.0f, -0.0f))) {} // -0 + v is v
    };
    // The triangle that vertex `t` closes, in kRascunho.
    Poligono triangulo(float *D, uint32_t t, const Escala &e) const
    {
        float *const r = D + 4u * kRascunho;
        for (uint32_t k = 0; k < 3u; ++k)
        {
            const uint32_t j = t - 2u + k;
            _mm_storeu_ps(r + 8u * k, mais(e.k0, vezes(e.k1, _mm_setr_ps(x[j], y[j], w[j], w[j]))));
            const float pesos[3] = {k == 2u ? 1.0f : 0.0f, k == 1u ? 1.0f : 0.0f, k == 0u ? 1.0f : 0.0f};
            std::memcpy(r + 8u * k + 5u, pesos, 12);
        }
        return {kRascunho, kRascunho + 6u};
    }
    // The planes, on the triangle in kRascunho, whose clip flags are the last three of `marcas`. An empty polygon: nothing is left.
    // `Anota`: how far along an edge the near or the far plane last cut it goes to `z14`.
    template <bool Anota> static uint64_t cortaTriangulo(float *D, Poligono &g, uint32_t &marcas, float *z14)
    {
        const auto juntas = [&marcas](uint32_t quantas, uint32_t &algum, uint32_t &todos_)
        {
            algum = 0u; todos_ = 63u;
            for (uint32_t k = 0; k < quantas; ++k) { algum |= marcas >> 6u * k; todos_ &= marcas >> 6u * k; }
        };
        const Poligono nada{0u, 0u};
        uint32_t algum, todos_;
        uint64_t cy = 12u + 3u;
        juntas(3u, algum, todos_);
        if (todos_ & 32u) { g = nada; return 12u; }
        if (algum & 32u)
        {
            cy += apara<Anota>(D, g, 2, false, 4u, &marcas, z14); // -z
            if (g.de == g.ate) return cy;
        }
        const __m128 primeiro = hFin(_mm_loadu_ps(D + 4u * g.de));
        marcas = marcas << 6 | hClip(primeiro, primeiro);
        juntas(4u, algum, todos_); // from here on nothing changes them: the vertices that a plane adds are not looked at
        cy += 11u - 3u;
        for (int k = 4; k >= 0; --k) // +z -y +y -x +x
        {
            cy += 3u;
            if ((algum & ((2u << k) - 1u)) == 0u) return cy;
            cy += 3u;
            if (todos_ >> k & 1u) { g = nada; return cy; }
            cy += k != 0 ? 3u : 0u;
            if ((algum >> k & 1u) == 0u) continue;
            cy += apara<Anota>(D, g, k >> 1, (k & 1) == 0, 3u, nullptr, z14);
            if (g.de == g.ate) return cy;
        }
        return cy;
    }
    // The strip, a triangle at a time: whole ones go on in the same strip, cut ones become a strip of their own. Returns the cycles.
    template <int P, class Entrega> uint64_t corta(VU1State &s, float *D, uint32_t top, uint32_t N, uint64_t cy, Entrega &&entrega)
    {
        const Variante &v = kVariante[P];
        const Escala escala(D);
        const __m128 centro = mais(reg(s, 5), zero()), fundo = todos(reg(s, 4), 2), nevoa = qw(D, 1014), fk = todos(nevoa, 2), f0 = vezes(todos(nevoa, 3), fk);
        const __m128 maximo = P == 0 ? hFin(_mm_set1_ps(s.i)) : _mm_set1_ps(255.0f), teto = vezes(qw(D, 1019), _mm_set1_ps(255.0f)), crua = _mm_loadu_ps(s.vf[10]), um = _mm_set1_ps(1.0f);
        const float *const malha = D + 4u * top;
        uint32_t inicio = uint32_t(s.vi[2]) & 0xFFFFu, outra = uint32_t(s.vi[3]) & 0xFFFFu, n = 0; // the open packet and its vertices
        const auto lugar = [&]() { return D + 4u * (inicio + 1u + 3u * n++); };
        const auto poe = [](float *q, __m128 st, __m128 cor, __m128 onde) { _mm_storeu_ps(q, _mm_blend_ps(st, _mm_loadu_ps(q), 8)); _mm_storeu_ps(q + 4, cor); _mm_storeu_ps(q + 8, onde); };
        const auto semDesenho = [](__m128 onde) { const __m128i i = _mm_castps_si128(onde); return _mm_castsi128_ps(_mm_blend_epi16(i, metade(_mm_or_si128(i, _mm_set1_epi32(0x8000))), 0xC0)); };
        const auto feito = [this](uint32_t i, int k) { return _mm_loadu_ps(pronto + 12u * i + 4u * uint32_t(k)); };
        const auto inteiro = [&](uint32_t i, bool desenha) { poe(lugar(), feito(i, 0), feito(i, 1), desenha ? feito(i, 2) : semDesenho(feito(i, 2))); };
        // The vertex that closes a triangle goes out with the fog of the one before it: the program loads it a step late.
        const auto fecha = [&](uint32_t i) { poe(lugar(), feito(i, 0), feito(i, 1), _mm_blend_ps(feito(i, 2), feito(i - 1u, 2), 8)); };
        uint32_t marcas = uint32_t(sai[0]) << 6 | sai[1], ultimo = 0, i = 2;
        uint8_t emZ[kMax]; // for ultimoZ()
        uint32_t quantos = 0, tira = ~0u;
        cy += 14u;
        for (bool acabou = false; !acabou;)
        {
            n = 0;
            cy += 2u;
            bool emTira = false;
            for (bool cheio = false; !cheio;)
            {
                const uint32_t t = i++; // the triangle t-2, t-1, t
                marcas = marcas << 6 | sai[t];
                cy += 10u;
                uint32_t virado;
                std::memcpy(&virado, malha + 16u * t + 2u, 4);
                if ((virado & 0x8000u) == 0u)
                {
                    cy += 6u;
                    if ((marcas & 0x3FFFFu) == 0u)
                    {
                        if (!emTira)
                        {
                            inteiro(t - 2u, false);
                            inteiro(t - 1u, false);
                            if constexpr (P == 0) { tira = t - 2u; quantos = 0; }
                            if constexpr (P == 0 || P == 3) _mm_store_ss(&s.vf[7][3], _mm_max_ss(_mm_sub_ss(_mm_mul_ss(_mm_load_ss(w + t - (P == 0 ? 2u : 1u)), fk), f0), zero()));
                            if constexpr (P == 2) _mm_store_ss(&s.vf[10][3], _mm_sub_ss(_mm_mul_ss(_mm_load_ss(w + t - 1u), fk), f0));
                        }
                        fecha(t);
                        cy += emTira ? v.tira : v.triangulo;
                        emTira = true;
                        cheio = n >= 56u;
                        if (!cheio) { cy += 2u; cheio = i == N; }
                        continue;
                    }
                    Poligono g = triangulo(D, t, escala);
                    if constexpr (P == 0) if (((sai[t - 2u] | sai[t - 1u] | sai[t]) & 48u) != 0u) emZ[quantos++] = uint8_t(t);
                    cy += cortaTriangulo<false>(D, g, marcas, nullptr);
                    if (g.de != g.ate)
                    {
                        const auto vertice = [&](uint32_t k, uint32_t q) { return hFin(_mm_loadu_ps(malha + 16u * (t - 2u + k) + 4u * q)); };
                        const __m128 p0 = vertice(0, 0), p1 = vertice(1, 0), p2 = vertice(2, 0), t0 = vertice(0, 1), t1 = vertice(1, 1), t2 = vertice(2, 1), c0 = vertice(0, 2), c1 = vertice(1, 2), c2 = vertice(2, 2);
                        const auto ponto = [&](uint32_t q, bool desenha)
                        {
                            const __m128 pesos = hFin(_mm_loadu_ps(D + 4u * q + 4u)), a = todos(pesos, 3), b = todos(pesos, 2), c = todos(pesos, 1);
                            const auto mistura = [&](__m128 v0, __m128 v1, __m128 v2) { return mais(mais(vezes(v0, a), vezes(v1, b)), vezes(v2, c)); };
                            const __m128 pos = mistura(p0, p1, p2), W = todos(pos, 3), Q = hFin(_mm_div_ps(um, W));
                            const __m128 nev = _mm_min_ps(_mm_max_ps(_mm_sub_ps(vezes(W, fk), f0), zero()), maximo);
                            const __m128 onde = hFtoi(_mm_blend_ps(mais(centro, vezes(_mm_blend_ps(pos, fundo, 4), Q)), nev, 8), 16.0f);
                            __m128 st = mistura(t0, t1, t2), cor = crua;
                            if constexpr (P == 2 || P == 3) st = _mm_blend_ps(st, um, 4);
                            if constexpr (P == 1 || P == 2) cor = hFtoi(_mm_min_ps(mistura(c0, c1, c2), teto), 1.0f);
                            if constexpr (P == 3)
                            {
                                const __m128 tom = mistura(c0, c1, c2), rampa = mais(zero(), vezes(todos(tom, 0), hFin(_mm_div_ps(um, todos(tom, 2)))));
                                cor = hFtoi(_mm_min_ps(_mm_blend_ps(rampa, tom, 8), teto), 1.0f);
                            }
                            poe(lugar(), vezes(st, Q), cor, desenha ? onde : semDesenho(onde));
                        };
                        // First, last, second, last but one...
                        uint32_t de = g.de, ate = g.ate;
                        for (uint32_t k = 0; de != ate; ++k)
                        {
                            if (k & 1u) { ate -= 2u; ponto(ate, k >= 2u); }
                            else { ponto(de, k >= 2u); de += 2u; }
                            cy += v.leque[k >= 2u];
                        }
                    }
                }
                // On to the next triangle, which starts a strip.
                emTira = false;
                marcas = marcas << 12 | uint32_t(sai[t - 1u]) << 6 | sai[t];
                cy += 6u;
                cheio = n >= 56u;
                if (!cheio) { cy += 2u; cheio = i == N; }
                if (!cheio) cy += 2u;
            }
            cy += 4u;
            ultimo = 0x8000u;
            if (n != 0u)
            {
                const uint32_t etiqueta = 0xFFFF8000u | n;
                std::memcpy(D + 4u * inicio, &etiqueta, 4);
                std::memcpy(D + 4u * inicio + 1u, D + 4u * 1018u + 1u, 12);
                cy = entrega(cy + 8u, inicio) + 1u;
                ultimo = inicio;
                std::swap(inicio, outra);
            }
            cy += 2u;
            acabou = i == N;
        }
        s.vi[1] = int32_t(ultimo); s.vi[2] = int32_t(inicio); s.vi[3] = int32_t(outra);
        s.clip = marcas & 0xFFFFFFu;
        if constexpr (P == 0) ficam(s, ultimoZ(s, emZ, quantos, tira, N, escala), w[N - 2u]);
        else if constexpr (P == 1) ficam(s, hS(teto, 2), 1.0f);
        else if constexpr (P == 2) ficam(s, hS(mais(escala.k0, vezes(escala.k1, _mm_set1_ps(w[N - 1u]))), 2), ultimo != 0x8000u ? palavraDe(D, 1018u, 3) : w[N - 1u]);
        else ficam(s, palavraDe(D, 1014u, 2), w[N - 1u]);
        return cy + 2u;
    }

    // What P1 leaves in vf14.z after a cut lot: how far along an edge the near or the far plane last cut it; if neither did
    // after the last strip started, z on the screen of vertex `tira`, its first one; without a strip, w. `emZ`: the triangles that those planes
    // may have cut since then. They are cut again, from the last one, on other memory: noting it down in every cut costs more.
    float ultimoZ(const VU1State &s, const uint8_t *emZ, uint32_t quantos, uint32_t tira, uint32_t N, const Escala &escala) const
    {
        for (float z; quantos != 0u;)
        {
            const uint32_t t = emZ[--quantos], nenhum = 0x7FC00001u;
            uint32_t marcas = uint32_t(sai[t - 2u]) << 12 | uint32_t(sai[t - 1u]) << 6 | sai[t];
            Poligono g = triangulo(ensaio(), t, escala);
            std::memcpy(&z, &nenhum, 4);
            cortaTriangulo<true>(ensaio(), g, marcas, &z);
            if (std::memcmp(&z, &nenhum, 4) != 0) return z;
        }
        return tira == ~0u ? w[N - 2u] : naTela(s, tira);
    }
    // vf14.z and vf15.w as the program leaves them: whatever it had there last, a word of the mesh or of the packet more often
    // than not. P3 writes the second one only in some lots.
    static float palavraDe(const float *D, uint32_t q, int c) { return D[4u * q + uint32_t(c)]; }
    void ficam(VU1State &s, float z14, float w15) { MalhaL::poeCatorze(s, &z14); std::memcpy(&s.vf[15][3], &w15, 4); quinze = true; }
    float naTela(const VU1State &s, uint32_t i) const { return hS(mais(mais(reg(s, 5), zero()), vezes(reg(s, 4), hFin(_mm_div_ps(_mm_set1_ps(1.0f), _mm_set1_ps(w[i]))))), 2); } // z, before it is converted

    // ---- What is kept, for PS2X_VU_HLE_VERIFY ----
    static constexpr bool ficaVf(int p, int r, int c) { return r < 14 && (kVariante[p].fica[r] >> c & 1) != 0; }
    static constexpr bool ficaVi(int r) { return r <= 4; }
    // All of the memory. `doLote`: what the lot wrote.
    static bool fica(const VU1State &s, uint32_t top, uint32_t N, Lote l, uint32_t q, uint32_t c, bool &doLote)
    {
        const uint32_t b = uint32_t(s.vi[1]) & 0xFFFFu;
        doLote = (q >= top && q < top + 4u * N) || (l == Lote::Cortado && q >= kRascunho && q < kRascunho + 6u && ((q & 1u) == 0u || c != 0u)) || (l == Lote::Desenhado && q >= b && q <= b + 3u * N && (c != 3u || (q - b) % 3u != 1u));
        return true;
    }

    // `entrega(cycles, q)` sends the packet at qword q, so many cycles after the start, and returns the cycles when it went.
    // Returns what became of the lot; `total`: its cycles, or 0 if it was not done, with nothing written: Fora, not covered;
    // Cortado, one that could take more than `maximo` cycles.
    template <int P, class Entrega> Lote desenha(VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint32_t maximo, uint64_t &total, Entrega &&entrega)
    {
        total = 0;
        quinze = P != 2;
        float *const D = reinterpret_cast<float *>(mem);
        const Variante &v = kVariante[P];
        if (!cobre(P, s, D, top, N))
            return Lote::Fora;
        const bool simples = (hW(D, 1023, 0) & 0xFFFFu) == 8u;
        const Lote l = transforma(s, D, top, N, !simples);
        const uint32_t fim = top + 4u * (N - 1u); // the last vertex
        const float cru = palavraDe(D, fim, 2);
        const __m128 teto = vezes(qw(D, 1019), _mm_set1_ps(255.0f));
        if (const uint32_t resto = uint32_t(ciclos(v.descarte, N)) + 100u; l == Lote::Cortado && cruzam(D, N, maximo - resto) > maximo - resto)
            return l;
        if (P != 2)
            naLuz(s, D, top, N);
        deixa<P>(s, D, top, N, !simples);
        if (P == 2)
        {
            std::memcpy(&s.vf[10][3], D + 4u * (top + 2u) + 3u, 4);
            _mm_store_ss(&s.vf[7][3], _mm_mul_ss(hFin(_mm_load_ss(D + 4u * 1019u + 3u)), _mm_set_ss(255.0f)));
        }
        const uint32_t saida = uint32_t(s.vi[2]) & 0xFFFFu, outra = uint32_t(s.vi[depoisDeEnviar(v, s.pc) ? 1 : 3]) & 0xFFFFu;
        s.vi[3] = int32_t(outra);
        if (l == Lote::Descartado)
        {
            s.vi[1] = int32_t(top);
            s.pc = v.fora;
            s.clip = recorte(D, N);
            total = ciclos(v.descarte, N);
            if constexpr (P == 0) ficam(s, w[N - 2u], w[N - 1u]);
            else if constexpr (P == 1) ficam(s, hS(teto, 2), 1.0f);
            else if constexpr (P == 2) MalhaL::poeCatorze(s, &cru);
            else ficam(s, palavraDe(D, 1014u, 2), w[N - 1u]);
            return l;
        }
        if (l == Lote::Cortado)
        {
            escreve<P, true>(s, D, top, N, pronto, false);
            s.vi[2] = int32_t(saida);
            total = corta<P>(s, D, top, N, ciclos(v.descarte, N), entrega);
            s.pc = v.cortado;
            return l;
        }
        const uint32_t n = 0xFFFF8000u | N; // end of packet, N vertices, through a 16-bit register
        std::memcpy(D + 4u * saida, &n, 4);
        std::memcpy(D + 4u * saida + 1u, D + 4u * 1018u + 1u, 12);
        escreve<P>(s, D, top, N, D + 4u * (saida + 1u), simples);
        s.vi[1] = int32_t(saida); s.vi[2] = int32_t(outra);
        s.pc = simples ? v.simples : v.limpo;
        if (!simples)
        {
            s.clip = 0u;
            if (P == 2)
                _mm_store_ss(&s.vf[10][3], _mm_max_ss(_mm_sub_ss(_mm_mul_ss(_mm_load_ss(w + N - 1u), todos(qw(D, 1014), 2)), _mm_mul_ss(todos(qw(D, 1014), 3), todos(qw(D, 1014), 2))), zero()));
        }
        const uint32_t onde = saida + 3u * N; // the last vertex of the packet: its position
        if (!simples)
        {
            if constexpr (P == 0) ficam(s, palavraDe(D, onde - 3u, 2), w[N - 1u]);
            else if constexpr (P == 1) ficam(s, hS(teto, 2), w[N - 1u]);
            else if constexpr (P == 2) MalhaL::poeCatorze(s, D + 4u * onde + 2u);
            else ficam(s, palavraDe(D, 1014u, 2), palavraDe(D, fim + 2u, 3));
        }
        else if constexpr (P == 0) ficam(s, palavraDe(D, top + 8u, 2), w[0]);
        else if constexpr (P == 1) ficam(s, naTela(s, N - 1u), palavraDe(D, onde - 3u, 3));
        else if constexpr (P == 2) ficam(s, naTela(s, N - 2u), hS(_mm_min_ps(_mm_loadu_ps(D + 4u * (top + 6u)), teto), 3));
        else
        {
            const __m128 luz = qw(D, fim + 2u);
            ficam(s, hS(mais(zero(), vezes(luz, hFin(_mm_div_ps(_mm_set1_ps(1.0f), todos(luz, 2))))), 0), w[N - 1u]);
        }
        total = entrega(ciclos(simples ? v.corte8 : v.desenho, N), saida) + kDepois;
        return l;
    }
    template <class Entrega> Lote desenha(int p, VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint32_t maximo, uint64_t &total, Entrega &&entrega)
    {
        if (s.pc == 0u)
        {
            const VU1State antes = s;
            const uint64_t cy = kPreparo[p];
            prepara(p, s, reinterpret_cast<const float *>(mem));
            const auto depois = [&](uint64_t ciclo, uint32_t q) { return entrega(ciclo + cy, q) - cy; };
            const Lote l = variante(p, s, mem, top, N, maximo, total, depois);
            if (total == 0u) s = antes;
            else total += cy;
            return l;
        }
        return variante(p, s, mem, top, N, maximo, total, entrega);
    }
    template <class Entrega> Lote variante(int p, VU1State &s, uint8_t *mem, uint32_t top, uint32_t N, uint32_t maximo, uint64_t &total, Entrega &&entrega)
    {
        switch (p)
        {
        case 0: return desenha<0>(s, mem, top, N, maximo, total, entrega);
        case 1: return desenha<1>(s, mem, top, N, maximo, total, entrega);
        case 2: return desenha<2>(s, mem, top, N, maximo, total, entrega);
        default: return desenha<3>(s, mem, top, N, maximo, total, entrega);
        }
    }
};
