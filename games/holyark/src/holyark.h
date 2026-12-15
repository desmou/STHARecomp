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
// 1 Melody, 2 Rodi, 5 Forte. A boss is one too while its fight lasts: 8 is Rodi in the first mine.
constexpr uint32_t kCharacters = 0x060207B0;
constexpr uint32_t kCharacterSize = 0xCC;
constexpr uint32_t kCharacterHp = 0x00; // word: life now
constexpr uint32_t kCharacterMp = 0x02; // word: magic points now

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
