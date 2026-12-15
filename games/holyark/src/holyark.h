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

// --- The camera -------------------------------------------------------------------------------------------
//
// Once a picture the main CPU makes the camera's matrix (kCameraBuild, from the routine that moves the map's
// objects, 0x0602E828): a look from the eye to the point looked at, each three longs (x, y, z, 16.16 fixed
// point, y down), with a roll (a word, 0x10000 a whole turn). With kCameraMode 1 to 3 two more turns, by the
// words kCameraTurnA and kCameraTurnB, go round it, and with 1 or 2 kCameraRise is added to the height of both
// points. The matrix goes to 0x06046A00 (the one before to 0x06046A40), from which the drawing takes the view
// (0x06040A64). Nothing else of the view is worked out from the party: on the map the eye is 0x2A behind the
// party and the point looked at 0x26 ahead (both 0x38 up), the second of the map's objects (0x06021A4C, the
// party being the first) half a square ahead, and each picture the game works both out again (0x0602E3FE on),
// first keeping the picture before's in kEyeBefore and kTargetBefore.
constexpr uint32_t kCameraBuild = 0x0603EDA0;
constexpr uint32_t kCameraBuildSize = 0x144; // (with its constants)
constexpr uint64_t kCameraBuildHash = 0x1B39BC32A86A0886ull;
constexpr uint32_t kEye = 0x060260A0;
constexpr uint32_t kTarget = 0x06026070;
constexpr uint32_t kEyeBefore = 0x06026040;
constexpr uint32_t kTargetBefore = 0x06026030;
constexpr uint32_t kCameraRoll = 0x06021874;
constexpr uint32_t kCameraMode = 0x0602187A; // (a byte)
constexpr uint32_t kCameraTurnA = 0x06021872;
constexpr uint32_t kCameraTurnB = 0x060262FC;
constexpr uint32_t kCameraRise = 0x060262B8;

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

// --- Drawing (the second CPU's) -------------------------------------------------------------------------
//
// The game's 3D is drawn by the second SH-2 (its work area at GBR 0x060FFC00): it transforms the vertices and
// writes the polygons into a list in work RAM (two, used in turn), which goes to the VDP1 by DMA. The 3D is
// clipped by the VDP1 to a user clipping rectangle, 8,16 to 343,223 of the 352 by 240 picture (a frame of a few
// dots round the view), whose command is copied from kViewCommands. Each drawing (0x0600EC06) works out from
// that rectangle a centre and size (GBR+0x94, GBR+0x330) that every vertex is tested against, but the test only
// marks vertices: in the battles and scenes compared, the same polygons were drawn with a view widened for it as
// without, polygons wholly beyond the 4:3 picture among them. Nothing is left out for being beyond the picture's
// sides, so a wide picture needs only the clipping widened (widescreen.cpp). Each list starts with a scaled sprite
// of one colour over the whole picture and more (0,0 to 527,359), which clears it; an outdoor scene's sky is a
// scroll screen shown in a window that matches the clipping rectangle. The battles' rooms end a little beyond the
// 4:3 picture's sides: there is no polygon there to draw.
constexpr uint32_t kViewCommands = 0x060FFEFC;   // (the user clipping and local origin commands, as sent)
constexpr uint32_t kPolygonLists[] = {0x060D4658, 0x060DD3D0};

} // namespace holyark
