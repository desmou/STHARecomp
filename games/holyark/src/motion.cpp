// SPDX-License-Identifier: GPL-3.0-only
// Smooth motion: the game draws pictures in between its own, with the camera part of the way.
//
// The game makes a picture every other frame, and its 3D moves in perspective: nothing of a picture can be moved
// as a whole to make one in between. But the game's own drawing is cheap, and a picture depends on the camera
// alone (and on where the things that move are, which move at the game's own rate). So a picture in between is
// the game's own: the port runs the frames that made the newest picture again (an in-between run, runtime/game.h
// Game::betweenRuns), and when the main CPU makes the camera's matrix from its handful of values (holyark.h, the
// camera) they are put part of the way from the picture before's (CameraBuilt). Which they are is kept here from
// the frames that count (not those run again, nor run ahead), with the frame each camera was made in: by the
// time the port runs a picture's frames again, the game has often made the next picture's camera already, so
// the camera made in a run is matched with the one made in the same frame when it counted, and the one made
// before that is the picture before's. The port makes in-between pictures only while the camera has been moving
// (BetweenWanted).
//
// STHA_CAMERA_TEST=t (a fraction): every picture is drawn with the camera that much of the way from the
// picture before's, for checking the camera alone (0: each picture as the one before was seen; 1: as the game
// has it).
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

    double g_test = -1; // (STHA_CAMERA_TEST)
    // The cameras the game made in the frames that count, the last few (by how many there have been), with the
    // frames they were made in
    struct Built {
        uint64_t frame;
        Camera camera;
    };
    constexpr uint64_t kKept = 8;
    Built g_built[kKept];
    uint64_t g_count = 0, g_countAsked = 0;
    uint64_t g_loads = 0;

    // The camera's matrix is about to be made from the values in memory
    bool CameraBuilt(Guest &guest) {
        const Camera now = Read(guest);
        const double t = satrecomp::BetweenFraction();
        if (t >= 0) {
            // An in-between run: the frames that made the newest picture again. The camera the game made in this
            // frame when it counted, and the one it made before that: the picture is drawn that much of the way
            // from the one to the other.
            for (uint64_t n = g_count; n > 1 && n + kKept > g_count + 1; n--) {
                const Built &built = g_built[(n - 1) % kKept];
                if (built.frame == satrecomp::FrameNumber() && built.camera == now) {
                    Write(guest, Between(g_built[(n - 2) % kKept].camera, now, t));
                    break;
                }
            }
            return false;
        }
        if (satrecomp::RunningAhead()) {
            return false; // (frames that will be taken back)
        }
        if (satrecomp::StateLoads() != g_loads) {
            g_loads = satrecomp::StateLoads();
            g_count = g_countAsked = 0;
        }
        g_built[g_count % kKept] = {satrecomp::FrameNumber(), now};
        g_count++;
        if (g_test >= 0 && g_count > 1) {
            Write(guest, Between(g_built[(g_count - 2) % kKept].camera, now, g_test));
        }
        return false; // (the game's routine makes the matrix)
    }

    // A new picture has been drawn: pictures in between it and the one before if the camera has been moving (the
    // last three it made are not all the same: the newest picture's may be the last but one)
    bool BetweenWanted() {
        const bool built = g_count != g_countAsked;
        g_countAsked = g_count;
        if (!built || g_count < 3) {
            return false;
        }
        const Camera &a = g_built[(g_count - 1) % kKept].camera, &b = g_built[(g_count - 2) % kKept].camera,
                     &c = g_built[(g_count - 3) % kKept].camera;
        return !(a == b) || !(b == c);
    }
} // namespace

void RegisterMotion() {
    using namespace satrecomp;
    static bool registered = false;
    if (registered) {
        return; // (RegisterGame can be called twice)
    }
    registered = true;
    if (const char *test = std::getenv("STHA_CAMERA_TEST")) {
        g_test = std::atof(test);
    }
    static const Lift lifts[] = {
        {"CameraBuild", kCameraBuild, kCameraBuildSize, kCameraBuildHash, CameraBuilt},
    };
    RegisterLifts(lifts, std::size(lifts));
    TheGame().betweenRuns = BetweenWanted;
}

} // namespace holyark
