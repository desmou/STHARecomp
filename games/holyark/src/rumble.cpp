// SPDX-License-Identifier: GPL-3.0-only
// Rumble: in a battle, the gamepad shakes when a party member is hurt or knocked out, taps when an enemy is
// destroyed, and shakes long when a boss is beaten.
//
//   Boss beaten              strong, 1.2 s       Party member knocked out   strong, 0.6 s
//   Party member hurt        medium, 0.15-0.25 s, more for a hit that took more of their life
//   Enemy destroyed          a tap of the small motor, at most one every kTapFrames
//
// The Saturn's pad had no motor, so the game never asks for this. All of it is read from the game's memory once
// a frame: everyone's life is the first word of their record (the party's 0 to 7, the enemies' 8 to 15), and
// only what goes down counts, so a battle being set up, healing and a life restored shake nothing. Watched only
// while a battle is on (kInBattle, in this frame and the one before), so that the map, the menus and the scenes,
// where those records are not the battle's, shake nothing; and started again whenever a save state is loaded,
// so that loading one is not taken for a hit.
//
// STHA_RUMBLE_LOG=1 prints each moment as it comes, with the frame and who (also with Rumble off: what would
// have shaken); SATRECOMP_RUMBLE_LOG=1 prints what is asked of the gamepad.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iterator>

#include "game.h"
#include "holyark.h"
#include "parts.h"

namespace holyark {

namespace {
    constexpr uint64_t kTapFrames = 12; // (200 ms: a group destroyed at once taps once)

    const bool g_log = std::getenv("STHA_RUMBLE_LOG") != nullptr;

    uint8_t Byte(uint32_t address) {
        const uint8_t *p = satrecomp::Ram(address);
        return p ? *p : 0;
    }
    uint16_t Life(int place) {
        return satrecomp::Ram16(kCharacters + kCharacterSize * place + kCharacterHp);
    }
    bool IsBoss(int place) {
        const uint16_t kind = satrecomp::Ram16(kCharacters + kCharacterSize * place + kEnemyKind);
        return std::find(std::begin(kBossKinds), std::end(kBossKinds), kind) != std::end(kBossKinds);
    }

    struct Seen {
        bool watching = false; // (the frame before was one to watch: what follows is that frame's)
        uint16_t life[kFirstEnemy + kEnemyPlaces] = {};
    };
    Seen g_seen;
    uint64_t g_loads = 0;
    uint64_t g_frames = 0, g_lastTap = 0; // (frames run, not counting those run ahead; the last enemy's tap)
    void (*g_frameBefore)() = nullptr;

    void Log(const char *what, int place, uint16_t was, uint16_t now) {
        if (g_log) {
            std::fprintf(stderr, "rumble: frame %llu, %s (record %d, life %u to %u)\n", static_cast<unsigned long long>(g_frames), what,
                         place, was, now);
        }
    }

    void Watch() {
        if (satrecomp::RunningAhead()) {
            return; // (frames that will be taken back: the next real frame is compared with the last real one)
        }
        Seen now;
        now.watching = Byte(kInBattle) == 1; // (Rumble asks nothing with the feature off)
        for (int place = 0; place < kFirstEnemy + kEnemyPlaces; place++) {
            now.life[place] = Life(place);
        }
        g_frames++;
        const uint64_t loads = satrecomp::StateLoads();
        const Seen was = g_seen;
        g_seen = now;
        if (loads != g_loads) {
            g_loads = loads;
            return;
        }
        if (!now.watching || !was.watching) {
            return;
        }
        // The party: knocked out (the strongest), or hurt, more for a hit that took more of their life
        bool knockedOut = false;
        float hurt = -1.0f;
        for (int place = 0; place < kPartyPlaces; place++) {
            if (now.life[place] < was.life[place]) {
                if (now.life[place] == 0) {
                    knockedOut = true;
                    Log("knocked out", place, was.life[place], now.life[place]);
                } else {
                    hurt = std::max(hurt, static_cast<float>(was.life[place] - now.life[place]) / was.life[place]);
                    Log("hurt", place, was.life[place], now.life[place]);
                }
            }
        }
        if (knockedOut) {
            satrecomp::Rumble(0, 1.0f, 0.7f, 600);
        } else if (hurt >= 0.0f) {
            satrecomp::Rumble(0, 0.5f + 0.3f * hurt, 0.35f, 150 + static_cast<int>(100.0f * hurt));
        }
        // The enemies: one destroyed is a tap, and a boss beaten the longest of all
        bool destroyed = false;
        for (int place = kFirstEnemy; place < kFirstEnemy + kEnemyPlaces; place++) {
            if (now.life[place] == 0 && was.life[place] > 0) {
                if (IsBoss(place)) {
                    Log("boss beaten", place, was.life[place], 0);
                    satrecomp::Rumble(0, 1.0f, 0.8f, 1200);
                } else {
                    Log("enemy destroyed", place, was.life[place], 0);
                    destroyed = true;
                }
            }
        }
        if (destroyed) {
            if (g_frames - g_lastTap >= kTapFrames) {
                g_lastTap = g_frames;
                satrecomp::Rumble(0, 0.0f, 0.3f, 50);
            } else if (g_log) {
                std::fprintf(stderr, "rumble: frame %llu, (no tap: one %llu frames ago)\n", static_cast<unsigned long long>(g_frames),
                             static_cast<unsigned long long>(g_frames - g_lastTap));
            }
        }
    }

    void AfterFrame() {
        if (g_frameBefore) {
            g_frameBefore();
        }
        Watch();
    }
} // namespace

void RegisterRumble() {
    satrecomp::Game &game = satrecomp::TheGame();
    if (game.frame == AfterFrame) {
        return; // (RegisterGame can be called twice: the toolkit calls it again for a game that lifts no routines)
    }
    game.rumble = "In battle the gamepad shakes when a party member is hurt, harder when one is knocked out, with a tap "
                  "when an enemy is destroyed, and long when a boss is beaten. The Saturn's pad had no motor: this is "
                  "added. For a gamepad that can rumble; on until turned off here.";
    g_frameBefore = game.frame;
    game.frame = AfterFrame;
}

} // namespace holyark
