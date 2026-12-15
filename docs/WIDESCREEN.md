# Widescreen

> **Experimental.** Widescreen is not finished. The game was made for a 4:3 picture, and parts of it
> are seen at the sides that were never meant to be: see [Known issues](#known-issues). The launcher
> and the game's menu mark the option "experimental". With it off the game is drawn as on the Saturn.

Part of [Shining the Holy Ark Recomp](../README.md). Off unless asked for: Widescreen on the
launcher's Options page, Aspect ratio in RecompLauncher's settings, Widescreen on the Display page of
the menu that Esc opens, or `--widescreen` when the game is started by hand. It needs the graphics
card's renderer (the default). The dungeons, the battles, the 3D scenes and the name entry's grid then
fill a 16:9 picture, with more of them at both sides.

## How

The game's 3D is drawn by its second CPU as the VDP1's polygons, clipped to a rectangle a few dots in
from the picture's sides (8,16 to 343,223 of 352 by 240). Its 3D code leaves nothing out for being
beyond the picture's sides: it draws polygons wholly beyond the 4:3 picture as well, and widening the
view it tests each corner against did not change one polygon (`games/holyark/src/holyark.h`, Drawing).
So nothing of the game's code is changed; `games/holyark/src/widescreen.cpp` tells the toolkit how the
game draws (`Game::wideViewClip`), and with a wide picture the toolkit:

- **widens the 3D view's rectangle** with the picture, keeping it as far from the wide picture's sides
  as it was from the 4:3 one's, so the walls, floors, ceilings, characters and enemies run on to the
  sides;
- **widens the sky** of an outdoor scene with it: the sky is a scroll screen shown in a window that
  matches the rectangle;
- **stretches the sprite of one colour** that the game clears the picture with at the start of each
  frame over the wide picture (moved with everything else, it left the left side uncleared, and old
  pictures stayed there);
- **keeps everything else to the 4:3 picture**, as the Saturn's own clipping does: the message
  windows, the portraits, the party's status and the battle's command icons stay in the middle, and
  what the game leaves beyond the 4:3 picture's sides (pieces of a window waiting to come in) is not
  seen. The game draws these as windows across the middle of the picture, not as gauges in its
  corners, so they stay where they are;
- **shows a frame without the 3D view in 4:3**, with black at the sides: the title, the movies, the
  screens between the scenes.

With a 4:3 picture none of this does anything.

## Seen so far

In runs with no window, the recording from power-on to the end of the fight with Rodi (39,300 frames)
and six random battles in the mine below the first (from save states of our own), each taken at 4:3
and at 16:9 and compared frame by frame (every 300 frames, every 150 for the random battles, and
every second frame over a walk with two turns in the first mine):

- The first mine, walking and turning: the corridor fills the picture, and the walls at the sides are
  there in every frame of a turn, none coming in late.
- The fight with Rodi and the random battles: the room or the corridor runs on at the sides, with the
  party's status, the command icons, the enemies and the spells in the middle.
- The opening's 3D scenes, outside the mine: the canyon, the rock and the sky fill the picture.
- The name entry: its green grid fills the picture, the letters stay in the middle.
- The logo, the movies, the title and the black screens between scenes keep to 4:3, with black at the
  sides.
- Inside the 4:3 picture's place the wide picture is the 4:3 one, dot for dot, but for the two things
  below: in every frame compared of the recording and the random battles.

## Known issues

- **The battles' rooms end at the sides.** In the fight with Rodi the room's wall stops a little
  beyond the 4:3 picture's left side and the floor has a dark gap at the right: there is no polygon
  there to draw (the room was made for what a 4:3 picture shows).
- **A scene's sky can show at a corner,** past the rock at the top of the wide picture, in the scenes
  outside the mine. It is the sky behind the scene, shown where the scene has no rock.
- **Mesh** (the checked half-shading of the command icons, and of a destroyed enemy's rubble) has its
  checks one dot over, because the picture is moved by an odd number of dots. It looks the same.
- **The long green bar** under a scene's message goes across the whole picture and is stretched with
  it; its shading is a dot off here and there.
- Not seen: a town, every dungeon after the first two mines, the other bosses, the maps and the menus
  beyond the party's status, and the game played by hand.
