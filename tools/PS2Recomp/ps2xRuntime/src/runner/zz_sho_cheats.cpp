// Cheats of Silent Hill Origins, shown on the cheats page of the in-game menu (ps2_cheats.h).
//
// The disc still carries part of the developers' cheat menu: the class "Cheats" (constructor 0x17C6C8, messages
// 0x17C868) with a table at 0x338758. The table is only sent out when an area starts ("ZoneActivate"), which is no use
// for a menu opened in the middle of one, so the same fields those cheats set are written here instead:
//   0x1D6C08 ()                   once per frame, the game's clock: invincibility, speed, health, a full magazine.
//   0x150F20 (attacks, dt)        resolves the hits of a frame: the factor on the damage enemies take.
// "Unlock Maps" is the developers' own code, called with the message it waits for. Left out: Enemy Poison, Turbo Mode
// and Unlock All, which nothing answers, and Complete Game, which counts as a finished game in the save.
//
// The other three did not exist and wrap the function that spends each thing:
//   0x137950 (player, amount)     stamina: not called at all.
//   0x137F08 (player, ...)        one shot: takes one round from the weapon in hand.
//   0x18F138 (inventory, &item)   one use: takes one point of wear from a melee weapon, which breaks at zero.
//
//   SHO_CHEATS=<name>[,<name>...]  switches cheats on from the start, for unattended tests: onehit, invincible, speed,
//                                  stamina, ammo, wear; heal and maps are done as soon as there is a player.
//   SHO_CHEATS_TRACE=1             prints the player's state every 2 s and each round and point of wear given back.
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"
#include "game_overrides.h"
#include "ps2_cheats.h"
#include "sho_cheats_logic.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <string_view>

namespace
{
    using namespace sho_cheats;

    enum ToggleIndex { kInvincible, kOneHit, kStamina, kAmmo, kWear, kSpeed, kToggleCount };
    enum ActionIndex { kHeal, kMaps, kActionCount };

    ps2_cheats::Toggle g_toggles[kToggleCount] = {
        {"Invencível", "Travis não perde vida."},
        {"Morte com um golpe", "Qualquer golpe ou tiro derruba o inimigo."},
        {"Fôlego infinito", "Correr e lutar não cansa."},
        {"Munição infinita", "A arma na mão fica sempre carregada."},
        {"Armas não quebram", "Armas de combate corpo a corpo não se desgastam."},
        {"Velocidade dupla", "Travis se move duas vezes mais rápido."},
    };
    ps2_cheats::Action g_actions[kActionCount] = {
        {"Encher a vida", "Recupera toda a vida."},
        {"Revelar os mapas", "Marca todos os mapas do jogo como encontrados."},
    };
    constexpr const char *kToggleNames[kToggleCount] = {"invincible", "onehit", "stamina", "ammo", "wear", "speed"};
    constexpr const char *kActionNames[kActionCount] = {"heal", "maps"};

    constexpr uint32_t kFrameClock = 0x001D6C08u, kResolveHits = 0x00150F20u, kCheatsMessage = 0x0017C868u;
    constexpr uint32_t kSpendStamina = 0x00137950u, kFireRound = 0x00137F08u, kUseItem = 0x0018F138u;
    PS2Runtime::RecompiledFunction g_frameClock = nullptr, g_resolveHits = nullptr, g_spendStamina = nullptr, g_fireRound = nullptr, g_useItem = nullptr;
    PlayerCheats g_playerCheats;
    bool g_trace = false;

    bool isOn(ToggleIndex index) { return g_toggles[index].on.load(std::memory_order_relaxed); }
    bool take(ActionIndex index) { return g_actions[index].requested.exchange(false, std::memory_order_relaxed); }
    bool playerExists(const uint8_t *rdram) { return player(rdram) != 0u; }

    void traceState(const uint8_t *rdram)
    {
        static auto last = std::chrono::steady_clock::time_point{};
        const auto now = std::chrono::steady_clock::now();
        if (now - last < std::chrono::seconds(2))
            return;
        last = now;
        const uint32_t p = player(rdram), item = currentWeapon(rdram);
        if (!p)
        {
            std::fprintf(stderr, "[sho-cheats] no player\n");
            return;
        }
        std::fprintf(stderr, "[sho-cheats] player %x health %.1f/%.1f stamina %.2f invincible %u speed %.1f", p, readFloat(rdram, p + kPlayerHealth),
                     readFloat(rdram, p + kPlayerMaxHealth), readFloat(rdram, p + 0x1ABCu), read32(rdram, p + kPlayerInvincible), readFloat(rdram, p + kPlayerSpeed));
        if (item)
            std::fprintf(stderr, " weapon category %u type %u wear %u rounds %u/%u", read32(rdram, item + kItemCategory), read32(rdram, item + kItemType),
                         read32(rdram, item + kItemWear), read32(rdram, item + kItemRounds), read32(rdram, item + kItemMagazineSize));
        std::fprintf(stderr, "\n");
    }

    // The clock function takes no arguments, so a call put in front of it only has to bring back sp and ra. The called
    // code may yield; it then returns to the clock's address through the dispatcher and finds the call still open.
    struct MapsCall
    {
        bool open = false;
        uint32_t sp = 0u, ra = 0u;

        bool run(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            sp = getRegU32(ctx, 29);
            ra = getRegU32(ctx, 31);
            open = true;
            const uint32_t message = sp - 0x20u;
            write32(rdram, message, read32(rdram, kUnlockMapsEvent));
            write32(rdram, message + 4u, 1u);
            setReturn(ctx, sp - 0x40u, kFrameClock);
            SET_GPR_U32(ctx, 4, read32(rdram, kCheatsObjectPointer));
            SET_GPR_U32(ctx, 5, message);
            return runtime->dispatchGuestBranch(rdram, ctx, kCheatsMessage, kFrameClock, kFrameClock, PS2Runtime::GuestBranchKind::DirectCall, "cheat");
        }

        void close(R5900Context *ctx)
        {
            setReturn(ctx, sp, ra);
            open = false;
            if (g_trace)
                std::fprintf(stderr, "[sho-cheats] maps done\n");
        }

        static void setReturn(R5900Context *ctx, uint32_t stack, uint32_t address)
        {
            SET_GPR_U32(ctx, 29, stack);
            SET_GPR_U32(ctx, 31, address);
        }
    } g_mapsCall;

    void frameStep(uint8_t *rdram, uint32_t who)
    {
        g_playerCheats.apply(rdram, who, isOn(kInvincible), isOn(kSpeed));
        if (isOn(kAmmo))
            fillMagazine(rdram);
        if (take(kHeal))
        {
            fillHealth(rdram, who);
            if (g_trace)
                std::fprintf(stderr, "[sho-cheats] health filled\n");
        }
    }

    void frameClockThunk(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (ctx->pc == kFrameClock)
        {
            if (g_mapsCall.open)
                g_mapsCall.close(ctx);
            else if (const uint32_t who = player(rdram))
            {
                frameStep(rdram, who);
                if (take(kMaps))
                {
                    if (!g_mapsCall.run(rdram, ctx, runtime))
                        return;
                    g_mapsCall.close(ctx);
                }
            }
            if (g_trace)
                traceState(rdram);
        }
        g_frameClock(rdram, ctx, runtime);
    }

    void resolveHitsThunk(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (ctx->pc == kResolveHits)
            applyDamageFactor(rdram, getRegU32(ctx, 4), isOn(kOneHit));
        g_resolveHits(rdram, ctx, runtime);
    }

    void spendStaminaThunk(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (ctx->pc == kSpendStamina && isOn(kStamina))
        {
            ctx->pc = getRegU32(ctx, 31);
            return;
        }
        g_spendStamina(rdram, ctx, runtime);
    }

    void fireRoundThunk(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (ctx->pc == kFireRound && isOn(kAmmo))
        {
            compensateShot(rdram);
            if (g_trace)
                std::fprintf(stderr, "[sho-cheats] round given back\n");
        }
        g_fireRound(rdram, ctx, runtime);
    }

    void useItemThunk(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (ctx->pc == kUseItem && isOn(kWear))
        {
            compensateWear(rdram, getRegU32(ctx, 5));
            if (g_trace)
                std::fprintf(stderr, "[sho-cheats] wear given back\n");
        }
        g_useItem(rdram, ctx, runtime);
    }

    bool wrap(PS2Runtime &runtime, uint32_t address, PS2Runtime::RecompiledFunction &original, PS2Runtime::RecompiledFunction thunk)
    {
        original = runtime.lookupFunction(address);
        return original && runtime.replaceFunction(address, thunk);
    }

    void switchOnFromEnvironment()
    {
        const char *value = std::getenv("SHO_CHEATS");
        std::string_view names = value ? value : "";
        while (!names.empty())
        {
            const size_t comma = names.find(',');
            const std::string_view name = names.substr(0, comma);
            for (int i = 0; i < kToggleCount; ++i)
                if (name == kToggleNames[i])
                    g_toggles[i].on = true;
            for (int i = 0; i < kActionCount; ++i)
                if (name == kActionNames[i])
                    g_actions[i].requested = true;
            names = comma == std::string_view::npos ? std::string_view{} : names.substr(comma + 1);
        }
    }

    void applyShoCheats(PS2Runtime &runtime)
    {
        const char *trace = std::getenv("SHO_CHEATS_TRACE");
        g_trace = trace && trace[0] == '1';
        if (!wrap(runtime, kFrameClock, g_frameClock, &frameClockThunk) || !wrap(runtime, kResolveHits, g_resolveHits, &resolveHitsThunk) ||
            !wrap(runtime, kSpendStamina, g_spendStamina, &spendStaminaThunk) ||
            !wrap(runtime, kFireRound, g_fireRound, &fireRoundThunk) || !wrap(runtime, kUseItem, g_useItem, &useItemThunk))
        {
            std::fprintf(stderr, "[sho-cheats] a function to wrap is missing: no cheats\n");
            return;
        }
        ps2_cheats::page() = {g_toggles, g_actions, &playerExists};
        switchOnFromEnvironment();
    }
}

PS2_REGISTER_GAME_OVERRIDE("Silent Hill Origins cheats", "SLUS_217.31", 0x001F61E0u, 0u, applyShoCheats)
