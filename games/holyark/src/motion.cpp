// SPDX-License-Identifier: GPL-3.0-only
// Smooth motion: the game draws pictures in between its own, with the camera part of the way.
//
// The game makes a picture every other frame, and its 3D moves in perspective: nothing of a picture can be moved
// as a whole to make one in between. But the game's own drawing is cheap, and a picture depends on the camera
// alone (and on where the things that move are, which move at the game's own rate). So a picture in between is
// the game's own: the main CPU makes the camera's matrix from a handful of values (holyark.h, the camera), and
// here they can be put part of the way from the picture before's before it does (CameraBuilt).
//
// STHA_CAMERA_TEST=t (a fraction): every picture is drawn with the camera that much of the way from the
// picture before's, for checking this part (0: each picture as the one before was seen; 1: as the game has it).
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iterator>

#include "game.h"
#include "holyark.h"
#include "lift.h"
#include "parts.h"

namespace holyark {

using satrecomp::Guest;

namespace {
    // What the camera's matrix is made from
    struct Camera {
        int32_t eye[3], target[3];
        uint16_t roll, turnA, turnB;
        int32_t rise;
        bool operator==(const Camera &) const = default;
    };

    Camera Read(Guest &guest) {
        Camera c;
        for (int i = 0; i < 3; i++) {
            c.eye[i] = static_cast<int32_t>(guest.Read32(kEye + 4 * i));
            c.target[i] = static_cast<int32_t>(guest.Read32(kTarget + 4 * i));
        }
        c.roll = guest.Read16(kCameraRoll);
        c.turnA = guest.Read16(kCameraTurnA);
        c.turnB = guest.Read16(kCameraTurnB);
        c.rise = static_cast<int32_t>(guest.Read32(kCameraRise));
        return c;
    }

    void Write(Guest &guest, const Camera &c) {
        for (int i = 0; i < 3; i++) {
            guest.Write32(kEye + 4 * i, static_cast<uint32_t>(c.eye[i]));
            guest.Write32(kTarget + 4 * i, static_cast<uint32_t>(c.target[i]));
        }
        guest.Write16(kCameraRoll, c.roll);
        guest.Write16(kCameraTurnA, c.turnA);
        guest.Write16(kCameraTurnB, c.turnB);
        guest.Write32(kCameraRise, static_cast<uint32_t>(c.rise));
    }

    int32_t Between(int32_t from, int32_t to, double t) {
        return static_cast<int32_t>(from + std::llround((static_cast<double>(to) - from) * t));
    }
    // (an angle the short way round)
    uint16_t BetweenAngle(uint16_t from, uint16_t to, double t) {
        return static_cast<uint16_t>(from + std::lround(static_cast<int16_t>(to - from) * t));
    }

    Camera Between(const Camera &from, const Camera &to, double t) {
        Camera c;
        for (int i = 0; i < 3; i++) {
            c.eye[i] = Between(from.eye[i], to.eye[i], t);
            c.target[i] = Between(from.target[i], to.target[i], t);
        }
        c.roll = BetweenAngle(from.roll, to.roll, t);
        c.turnA = BetweenAngle(from.turnA, to.turnA, t);
        c.turnB = BetweenAngle(from.turnB, to.turnB, t);
        c.rise = Between(from.rise, to.rise, t);
        return c;
    }

    double g_test = -1;      // (STHA_CAMERA_TEST)
    Camera g_before;         // the camera of the picture before
    bool g_haveBefore = false;
    uint64_t g_loads = 0;

    // The camera's matrix is about to be made from the values in memory: for the test, they are put part of the way
    bool CameraBuilt(Guest &guest) {
        const Camera now = Read(guest);
        if (satrecomp::StateLoads() != g_loads) {
            g_loads = satrecomp::StateLoads();
            g_haveBefore = false;
        }
        if (g_haveBefore) {
            Write(guest, Between(g_before, now, g_test));
        }
        g_before = now;
        g_haveBefore = true;
        return false; // (the game's routine makes the matrix)
    }
} // namespace

void RegisterMotion() {
    using namespace satrecomp;
    if (const char *test = std::getenv("STHA_CAMERA_TEST")) {
        g_test = std::atof(test);
        static const Lift lifts[] = {
            {"CameraBuild", kCameraBuild, kCameraBuildSize, kCameraBuildHash, CameraBuilt},
        };
        RegisterLifts(lifts, std::size(lifts));
    }
}

} // namespace holyark
