// SPDX-License-Identifier: GPL-3.0-only
// Widescreen (experimental). The game draws its 3D (the dungeons, the battles, its scenes) with the VDP1 inside a
// user clipping rectangle a few dots in from the picture's sides, and leaves nothing out for being beyond the 4:3
// picture (holyark.h). So the toolkit widens that rectangle with the picture, keeping its distance from the sides,
// and the sky's window with it, as it matches the rectangle; it stretches the sprite of one colour that the game
// clears the picture with each frame over the wide one; and it keeps the rest of the VDP1's work (the windows, the
// party's status, the menus, and what the game leaves beyond the picture's edges) to the 4:3 picture, as on the
// Saturn (Game::wideViewClip). A frame with the 3D view is shown wide, and one without it (the title, the movies)
// in 4:3 with black at the sides.
//
// With a 4:3 picture nothing here does anything: the game runs as it is.
#include "game.h"
#include "parts.h"

namespace holyark {

void RegisterWidescreen() {
    satrecomp::Game &game = satrecomp::TheGame();
    game.wideExperimental = true;
    game.wideViewClip = 16; // (the game's is 8 dots in at each side)
}

} // namespace holyark
