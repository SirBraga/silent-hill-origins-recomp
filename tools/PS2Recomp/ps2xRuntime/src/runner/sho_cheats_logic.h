// What the cheats of Silent Hill Origins read and write in the game's memory (used by sho_cheats.cpp, which has the
// overview; tested by ps2recomp/diagnostics/sho_cheats_test.cpp). Everything here works on a plain RAM image.
#pragma once

#include <cstdint>
#include <cstring>

namespace sho_cheats
{
    constexpr uint32_t kRamSize = 0x02000000u;

    constexpr uint32_t kUnlockMapsEvent = 0x006BF930u;   // holds the pointer that identifies the message
    constexpr uint32_t kCheatsObjectPointer = 0x00338754u; // the developers' "Cheats" object

    constexpr uint32_t kPlayerPointer = 0x006F895Cu;
    constexpr uint32_t kPlayerMaxHealth = 0xBD8u, kPlayerHealth = 0xBDCu, kPlayerSpeed = 0xE80u, kPlayerInvincible = 0xF64u;
    constexpr float kNormalSpeed = 1.0f, kDoubleSpeed = 2.0f;

    constexpr uint32_t kAttacksDamageFactor = 0x2888u; // in the object that resolves the hits the enemies take
    constexpr float kNormalDamage = 1.0f, kDeadlyDamage = 10000.0f;

    constexpr uint32_t kInventoryPointer = 0x00338B2Cu, kInventoryWeapon = 0x6Cu;
    constexpr uint32_t kItemCategory = 0x50u, kItemType = 0x54u, kItemWear = 0x58u, kItemMagazineSize = 0x60u, kItemRounds = 0x64u;
    constexpr uint32_t kCategoryMelee = 2u, kCategoryGun = 3u;
    constexpr uint32_t kTypeThrown = 0xAu;       // leaves the hand when used: its count is not wear
    constexpr uint32_t kEndless = 999999u;       // the game's own mark for "never runs out"
    constexpr uint32_t kLargestMagazine = 1000u; // sanity limit on what is read as a magazine

    inline bool validPointer(uint32_t address) { return address >= 0x00100000u && address < kRamSize - 0x4000u && (address & 3u) == 0u; }

    inline uint32_t read32(const uint8_t *ram, uint32_t address)
    {
        uint32_t value;
        std::memcpy(&value, ram + (address & (kRamSize - 1u)), sizeof(value));
        return value;
    }

    inline void write32(uint8_t *ram, uint32_t address, uint32_t value)
    {
        std::memcpy(ram + (address & (kRamSize - 1u)), &value, sizeof(value));
    }

    inline float readFloat(const uint8_t *ram, uint32_t address)
    {
        const uint32_t bits = read32(ram, address);
        float value;
        std::memcpy(&value, &bits, sizeof(value));
        return value;
    }

    inline void writeFloat(uint8_t *ram, uint32_t address, float value)
    {
        uint32_t bits;
        std::memcpy(&bits, &value, sizeof(bits));
        write32(ram, address, bits);
    }

    inline uint32_t player(const uint8_t *ram)
    {
        const uint32_t address = read32(ram, kPlayerPointer);
        return validPointer(address) && readFloat(ram, address + kPlayerMaxHealth) > 0.0f ? address : 0u;
    }

    inline uint32_t currentWeapon(const uint8_t *ram)
    {
        const uint32_t inventory = read32(ram, kInventoryPointer);
        if (!validPointer(inventory))
            return 0u;
        const uint32_t item = read32(ram, inventory + kInventoryWeapon);
        return validPointer(item) ? item : 0u;
    }

    // Runs every frame. The game clears these when an area starts, so an active cheat is written again each time; one
    // that was just switched off puts the game's own value back once and then leaves the field to the game.
    struct PlayerCheats
    {
        bool invincibleApplied = false, speedApplied = false;

        void apply(uint8_t *ram, uint32_t player, bool invincible, bool speed)
        {
            if (invincible || invincibleApplied)
                write32(ram, player + kPlayerInvincible, invincible ? 1u : 0u);
            if (speed || speedApplied)
                writeFloat(ram, player + kPlayerSpeed, speed ? kDoubleSpeed : kNormalSpeed);
            invincibleApplied = invincible;
            speedApplied = speed;
        }
    };

    inline void fillHealth(uint8_t *ram, uint32_t player)
    {
        write32(ram, player + kPlayerHealth, read32(ram, player + kPlayerMaxHealth));
    }

    // Called right before the hits of a frame are resolved; the factor only counts for hits on enemies.
    inline void applyDamageFactor(uint8_t *ram, uint32_t attacks, bool deadly)
    {
        if (!validPointer(attacks))
            return;
        if (deadly)
            writeFloat(ram, attacks + kAttacksDamageFactor, kDeadlyDamage);
        else if (readFloat(ram, attacks + kAttacksDamageFactor) == kDeadlyDamage)
            writeFloat(ram, attacks + kAttacksDamageFactor, kNormalDamage);
    }

    inline bool isGunWithMagazine(const uint8_t *ram, uint32_t item)
    {
        const uint32_t size = item ? read32(ram, item + kItemMagazineSize) : 0u;
        return item && read32(ram, item + kItemCategory) == kCategoryGun && size > 0u && size <= kLargestMagazine;
    }

    inline void fillMagazine(uint8_t *ram)
    {
        const uint32_t item = currentWeapon(ram);
        if (!isGunWithMagazine(ram, item))
            return;
        const uint32_t size = read32(ram, item + kItemMagazineSize);
        if (static_cast<int32_t>(read32(ram, item + kItemRounds)) < static_cast<int32_t>(size))
            write32(ram, item + kItemRounds, size);
    }

    // Called right before the game takes one round: the magazine ends the shot as full as it started.
    inline void compensateShot(uint8_t *ram)
    {
        const uint32_t item = currentWeapon(ram);
        if (isGunWithMagazine(ram, item))
            write32(ram, item + kItemRounds, read32(ram, item + kItemRounds) + 1u);
    }

    // Called right before the game takes one point of wear. The real value never changes, so switching the cheat off
    // leaves the weapon as it was, also in a save.
    inline void compensateWear(uint8_t *ram, uint32_t itemSlot)
    {
        if (!validPointer(itemSlot))
            return;
        const uint32_t item = read32(ram, itemSlot);
        if (!validPointer(item) || read32(ram, item + kItemCategory) != kCategoryMelee || read32(ram, item + kItemType) == kTypeThrown)
            return;
        const uint32_t wear = read32(ram, item + kItemWear);
        if (wear < kEndless - 1u)
            write32(ram, item + kItemWear, wear + 1u);
    }
}
