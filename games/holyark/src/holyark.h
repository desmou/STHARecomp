// SPDX-License-Identifier: GPL-3.0-only
// Shining the Holy Ark (Saturn, USA, MK-81306 V1.003): what its code and memory have been found to be, by
// reading the program as it runs (1ST.BIN at 0x06004000; the code of battles, the X78.BIN and X79.BIN
// overlays, and of each map, in its .MDX file). Addresses are the Saturn's.
#pragma once

#include <cstdint>

namespace holyark {

// --- The party ------------------------------------------------------------------------------------------
//
// One record for each character the game knows, 0xCC bytes each, whether in the party or not: 0 Arthur,
// 1 Melody, 2 Rodi, 5 Forte (0 to 7 are the party's). In a battle, 8 to 15 are its enemies, a place each:
// set as the battle starts (a frame or two before kInBattle) and left as they were after it.
constexpr uint32_t kCharacters = 0x060207B0;
constexpr uint32_t kCharacterSize = 0xCC;
constexpr uint32_t kCharacterHp = 0x00; // word: life now
constexpr uint32_t kCharacterMp = 0x02; // word: magic points now
constexpr int kPartyPlaces = 8;
constexpr int kFirstEnemy = 8;
constexpr int kEnemyPlaces = 8;
// An enemy's kind (a word): 0xFFFF for a place no enemy has. Seen in the first mines: 0, 3 and 9 for those met
// at random, 0x65 for Rodi.
constexpr uint32_t kEnemyKind = 0x1C;
constexpr uint16_t kNoEnemy = 0xFFFF;
// The kinds that are bosses: nothing else in a battle's memory has been found to tell a boss's fight from
// another, so each boss is named here as it is met
constexpr uint16_t kBossKinds[] = {
    0x65, // Rodi, in the first mine
};

// Where the party is on a map: 16.16 fixed point, 160 to a square of the map's grid
constexpr uint32_t kPartyX = 0x060219C4;
constexpr uint32_t kPartyY = 0x060219C8;
constexpr uint32_t kPartyZ = 0x060219CC;
// Which way it faces (a word): 0 is +x, 0x4000 +z, 0x8000 -x, 0xC000 -z; turning left adds 0x4000
constexpr uint32_t kPartyFacing = 0x06021A0C;

// --- Battles ----------------------------------------------------------------------------------------------
//
// A byte that is 1 from the moment a battle starts (the screen it starts on) until it is over and its last
// words (experience, coins, what was found) are gone, and 0 everywhere else: on the map, in menus, in scenes.
// The main program sets it at 0x06015B54 and clears it at 0x06015DF0.
constexpr uint32_t kInBattle = 0x0601F707;

// In a battle, each side's life, 12 bytes for each place (life the first word): 0 to 7 the party's
// characters in kCharacters' order, 8 and on the enemies'. It changes a little before kCharacters does.
constexpr uint32_t kBattleLife = 0x060CBD70;
constexpr uint32_t kBattleLifeSize = 0x0C;

} // namespace holyark
