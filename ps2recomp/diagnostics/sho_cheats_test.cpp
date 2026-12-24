// Tests of the cheats' memory logic (ps2recomp/overrides/sho_cheats_logic.h) and of their registry on made-up RAM.
//   clang++ -std=c++20 -I ps2recomp/overrides -I tools/PS2Recomp/ps2xRuntime/include ps2recomp/diagnostics/sho_cheats_test.cpp -o sho_cheats_test
#include "ps2_cheats.h"
#include "sho_cheats_logic.h"

#include <cstdio>
#include <vector>

using namespace sho_cheats;

namespace
{
    constexpr uint32_t kPlayer = 0x00900000u, kInventory = 0x00910000u, kItem = 0x00920000u, kSlot = 0x00930000u, kAttacks = 0x00940000u;
    int g_failures = 0;

    void check(bool ok, const char *what)
    {
        std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
        g_failures += ok ? 0 : 1;
    }

    struct Ram
    {
        std::vector<uint8_t> bytes = std::vector<uint8_t>(kRamSize);
        uint8_t *data() { return bytes.data(); }
        void set(uint32_t address, uint32_t value) { write32(data(), address, value); }
        uint32_t get(uint32_t address) { return read32(data(), address); }

        void hold(uint32_t category, uint32_t type, uint32_t wear, uint32_t rounds, uint32_t magazine)
        {
            set(kInventoryPointer, kInventory);
            set(kInventory + kInventoryWeapon, kItem);
            set(kSlot, kItem);
            set(kItem + kItemCategory, category);
            set(kItem + kItemType, type);
            set(kItem + kItemWear, wear);
            set(kItem + kItemRounds, rounds);
            set(kItem + kItemMagazineSize, magazine);
        }
    };

    void testAmmo()
    {
        Ram ram;
        ram.hold(kCategoryGun, 1, 1, 3, 10);
        compensateShot(ram.data());
        check(ram.get(kItem + kItemRounds) - 1u == 3u, "a shot leaves the magazine as it was");
        fillMagazine(ram.data());
        check(ram.get(kItem + kItemRounds) == 10u, "the magazine is filled");
        ram.hold(kCategoryGun, 1, 1, 3, kEndless);
        fillMagazine(ram.data());
        compensateShot(ram.data());
        check(ram.get(kItem + kItemRounds) == 3u, "a weapon the game never empties is left alone");
        ram.hold(kCategoryMelee, 1, 7, 0, 10);
        fillMagazine(ram.data());
        compensateShot(ram.data());
        check(ram.get(kItem + kItemRounds) == 0u, "a melee weapon gets no rounds");
    }

    void testWear()
    {
        Ram ram;
        ram.hold(kCategoryMelee, 1, 1, 0, 0);
        compensateWear(ram.data(), kSlot);
        check(ram.get(kItem + kItemWear) - 1u == 1u, "a blow does not break a weapon about to break");
        ram.hold(kCategoryMelee, kTypeThrown, 1, 0, 0);
        compensateWear(ram.data(), kSlot);
        check(ram.get(kItem + kItemWear) == 1u, "thrown objects are still spent");
        ram.hold(kCategoryMelee, 1, kEndless, 0, 0);
        compensateWear(ram.data(), kSlot);
        check(ram.get(kItem + kItemWear) == kEndless, "the game's mark for endless is kept");
        ram.hold(0, 2, 4, 0, 0);
        compensateWear(ram.data(), kSlot);
        check(ram.get(kItem + kItemWear) == 4u, "health items are still spent");
    }

    void testNothingLoaded()
    {
        Ram ram;
        const std::vector<uint8_t> before = ram.bytes;
        fillMagazine(ram.data());
        compensateShot(ram.data());
        compensateWear(ram.data(), 0u);
        compensateWear(ram.data(), kSlot);
        check(ram.bytes == before && player(ram.data()) == 0u, "with nothing loaded no memory changes and there is no player");
        ram.set(kPlayerPointer, 0xDEADBEEFu);
        ram.set(kInventoryPointer, 0xFFFFFFFCu);
        check(player(ram.data()) == 0u && currentWeapon(ram.data()) == 0u, "wild pointers are refused");
    }

    void testPlayer()
    {
        Ram ram;
        ram.set(kPlayerPointer, kPlayer);
        check(player(ram.data()) == 0u, "a player without health is not ready");
        writeFloat(ram.data(), kPlayer + kPlayerMaxHealth, 100.0f);
        writeFloat(ram.data(), kPlayer + kPlayerHealth, 12.0f);
        check(player(ram.data()) == kPlayer, "the player is found");
        fillHealth(ram.data(), kPlayer);
        check(readFloat(ram.data(), kPlayer + kPlayerHealth) == 100.0f, "health is filled up to the player's maximum");
    }

    void testPlayerCheats()
    {
        Ram ram;
        PlayerCheats cheats;
        ram.set(kPlayer + kPlayerInvincible, 7u);
        writeFloat(ram.data(), kPlayer + kPlayerSpeed, 1.5f);
        cheats.apply(ram.data(), kPlayer, false, false);
        check(ram.get(kPlayer + kPlayerInvincible) == 7u && readFloat(ram.data(), kPlayer + kPlayerSpeed) == 1.5f, "switched off, the game's values are left alone");
        cheats.apply(ram.data(), kPlayer, true, true);
        ram.set(kPlayer + kPlayerInvincible, 0u);
        writeFloat(ram.data(), kPlayer + kPlayerSpeed, 1.0f);
        cheats.apply(ram.data(), kPlayer, true, true);
        check(ram.get(kPlayer + kPlayerInvincible) == 1u && readFloat(ram.data(), kPlayer + kPlayerSpeed) == 2.0f, "switched on, they survive the start of an area");
        cheats.apply(ram.data(), kPlayer, false, false);
        check(ram.get(kPlayer + kPlayerInvincible) == 0u && readFloat(ram.data(), kPlayer + kPlayerSpeed) == 1.0f, "switching off restores the normal values");
    }

    void testDamage()
    {
        Ram ram;
        writeFloat(ram.data(), kAttacks + kAttacksDamageFactor, 1.0f);
        applyDamageFactor(ram.data(), kAttacks, true);
        check(readFloat(ram.data(), kAttacks + kAttacksDamageFactor) == kDeadlyDamage, "one hit kills");
        applyDamageFactor(ram.data(), kAttacks, false);
        check(readFloat(ram.data(), kAttacks + kAttacksDamageFactor) == 1.0f, "switching off restores the normal damage");
        writeFloat(ram.data(), kAttacks + kAttacksDamageFactor, 0.5f);
        applyDamageFactor(ram.data(), kAttacks, false);
        check(readFloat(ram.data(), kAttacks + kAttacksDamageFactor) == 0.5f, "another factor of the game's is kept");
    }

    void testRegistry()
    {
        check(!ps2_cheats::available(), "no page without a game");
        static ps2_cheats::Toggle toggles[2] = {{"a", ""}, {"b", ""}};
        ps2_cheats::page() = {toggles, {}, nullptr};
        check(ps2_cheats::available() && ps2_cheats::activeCount() == 0, "cheats start switched off");
        toggles[1].on = true;
        check(ps2_cheats::activeCount() == 1, "the active ones are counted");
        ps2_cheats::switchAllOff();
        check(ps2_cheats::activeCount() == 0, "all are switched off at once");
    }
}

int main()
{
    testAmmo();
    testWear();
    testNothingLoaded();
    testPlayer();
    testPlayerCheats();
    testDamage();
    testRegistry();
    std::printf("%d failures\n", g_failures);
    return g_failures ? 1 : 0;
}
