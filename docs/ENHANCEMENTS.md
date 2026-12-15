# Enhancements: rumble, widescreen, smooth motion

Part of [Shining the Holy Ark Recomp](../README.md). The plan for the three things the port is to add of
its own, as [Mega Man 8 Recomp](https://github.com/desmou/MM8Recomp) added them to that game, taken one at a
time in the order below. Each step says what is there to build on, what has to be found out about the game,
what is to be made, and when it is done. This file is kept up to date as the work goes: the table below says
where each step is, and a step's own section gets what was found.

| Step | What | State |
| --- | --- | --- |
| 0 | Battles (and a town) in an input recording | Not started |
| 1 | Rumble | Not started |
| 2 | Widescreen (experimental) | Not started |
| 3 | Smooth motion on a 120 Hz screen | Not started |

States: Not started, Under way, Done, Stopped (with the reason, and the question for the maintainer).

## For every step

- **Off is the Saturn.** Each feature is optional. With it off the game runs exactly as it did, and
  `python tools/dev.py check 27000 games/holyark/movies/title_and_opening.txt` (and the same for every other
  recording) still passes: translated code and interpreter alike, two runs alike.
- **What is found out about the game** (addresses of its routines and of what it keeps in memory, what each
  is for) goes in `games/holyark/src/holyark.h`, as `mm8.h` has Mega Man 8's; the code in `games/holyark/src/`,
  one file per feature (`rumble.cpp`, `widescreen.cpp`, `motion.cpp`), registered from `game.cpp`. A routine
  of the game is changed or watched by a lift (`lift.h`: its address, size and hash, so that a disc that is
  not this one leaves it alone).
- **The toolkit** is changed only in its own clone (beside this repository, branch `stha`), committed there,
  and copied in with `satrecomp/tools/sync-toolkit.sh`: never in `satrecomp/` here. Each such change is listed
  in `THIRD_PARTY_NOTICES.md`.
- **Tests** run with no window and no sound (`--headless`, `SDL_AUDIODRIVER=dummy`), from the recordings in
  `games/holyark/movies/` or save states made from them, and are judged by what they print and by pictures
  (`--shot-every N:PREFIX`, contact sheets). The GPU renderer (`--video gpu`) is the one widescreen and smooth
  motion are for.
- **Nothing from the game** is committed: no pictures, sound, save states or block lists (`tools/audit.sh`).
- **What a player sees**: each feature gets its document (`docs/RUMBLE.md`, `docs/WIDESCREEN.md`,
  `docs/SMOOTH_MOTION.md`, as Mega Man 8's), a line in the README's list of what the port adds, and its place
  in the launchers and `recomplauncher.json` where Mega Man 8 has it (widescreen and smooth motion on the
  Options page and in RecompLauncher's settings; rumble in the game's own menu, on unless turned off). A change
  to the game's sources or to a recording changes the name of a build: `python launcher/package.py --check`
  then says what `prepare.done` in `recomplauncher.json` must become.

## Step 0: battles in a recording

No battle has come up yet: about ten minutes of wandering the first mine met none. So the code of the
battles has never run translated, and the check has never covered it. Rumble is mostly about battles, and
widescreen and smooth motion must be seen in them.

To find out: how a battle starts (an encounter counter or chance in memory, or story fights only in the first
mine) and where the first one can be reached, then a town and its people. To make: the opening recording
carried on, or a second recording, through at least one battle won (attacks, a spell, damage taken, an enemy
destroyed) and into a town; its blocks recorded and translated; `RECORDINGS` in `tools/dev.py` updated, so that
a player's setup records it too (and the setup kept to a few minutes).

Done when the check passes for every recording, the battle's code runs translated (`--stats`: no block of it
interpreted), and contact sheets of the battle and the town look right.

## Step 1: rumble

There to build on: the toolkit offers the feature when the game's sources set `Game::rumble` (what shakes,
for the menu) and ask for it with `satrecomp::Rumble(player, low, high, ms)`; it does nothing in frames run
ahead; `StateLoads()` says when a save state was loaded, so that watching the game's memory from frame to
frame starts again. Mega Man 8's `games/megaman8/src/rumble.cpp` watches memory once a frame (`Game::frame`)
and catches two moments by lifts on the game's routines.

The Saturn's pad had no motor, so this is new. The table to start from, the same strengths as Mega Man 7, V
and 8 have, put to a game of turn-based battles:

| What happens | Rumble |
| --- | --- |
| A boss is beaten | Strong, 1.2 s |
| A party member is knocked out | Strong, 0.6 s |
| A party member is hurt | Medium, 0.15 to 0.25 s: longer and stronger the more of their life it took |
| An enemy is destroyed | A light tap, at most one every 12 frames |

To find out: where the party's life is kept (the status screen shows it), where a battle's enemies and their
life are, how a boss fight is told from another, and a sure sign that a battle is on (nothing shakes in
menus, movies, scenes or on the map). To make: `rumble.cpp`, its addresses in `holyark.h`, and a log of every
rumble asked for (an environment variable, as `MM7_RUMBLE_LOG` is in Mega Man 7 Recomp) to test it with.

Done when the feature is listed by `--list-features`, the battle recording's log shows each kind of moment
above shaking as the table says and nothing outside battles, loading a save state shakes nothing, the check
passes, and `docs/RUMBLE.md` says what shakes and when.

## Step 2: widescreen (experimental)

There to build on: `--widescreen` (GPU renderer) widens the VDP1's drawing area, runs each line of the scroll
screens further at both sides, and carries the rotation screen (the 3D floor) on beyond the picture's edges,
so a 3D game whose code does not cull by the screen's left and right edges shows more at the sides with
nothing changed (`satrecomp/docs/VIDEO.md`, Widescreen). The game's sources then say what of the 2D display
belongs at the edges (`Game::wideSplits`, `wideSplitsOn`), which screens keep to 4:3 with black at the sides
(`pillarbox`), and which 2D screens they fill wider themselves (`wideScene`); `wideExperimental` marks it
unfinished.

To find out, in the dungeons, the towns and the battles: whether the game leaves out walls, floor or enemies
beyond the 4:3 picture's sides (culling by the screen's edges, or a view that is narrower than it is drawn),
and if so where its 3D code decides it, so that a lift can widen that decision; what the frames of the
dungeon view are (the walls are the VDP1's polygons, the floor the rotation screen); where the message
windows, portraits, the party's status and the battle's menus are drawn; which screens are 2D only (title,
name entry, maps, the movies) and stay 4:3.

To make: `widescreen.cpp`, with whatever the game needs so that the sides are whole; the status and menus
either in the middle or at the edges, as reads best; `wideExperimental` until it has been played through.

Done when, over the recordings, the 3D views (dungeon, town, battle) fill 16:9 with nothing missing or
appearing late at the sides (contact sheets of the same frames at 4:3 and at 16:9, side by side), the 2D
screens are 4:3 between black bars, the check passes with it off, and `docs/WIDESCREEN.md` lists what was
seen and its known issues, as Mega Man 8's does.

## Step 3: smooth motion on a 120 Hz screen

There to build on, and its limits: the toolkit's in-between pictures move the scroll screens by how far each
row scrolled, and the VDP1's work by a name the game's sources write into a local coordinates command
(`MotionName`): what is drawn from that origin moves as the origin moved, as a whole. Mega Man 8's
`motion.cpp` names each object's sprite so. The rotation screen is not moved, and a thing's shape never
changes between pictures. A first-person view is neither: every step or turn changes the perspective of every
wall, and the floor is the rotation screen. So this step needs new work in the toolkit, not only the game's
sources.

To find out first: how many pictures a second the game makes in the dungeon, in a town and in a battle (if it
is 30 or 20 while walking, in-between pictures help more than in Mega Man 8, and they have to span the frames
the game takes over one); how the game draws its walls (polygon lists from its 3D code, and whether a wall
can be told from one frame to the next); how it sets the floor (the rotation parameter tables).

To make, in the toolkit: in-between pictures for polygons whose corners move apart from each other (each
polygon matched to the frame before's by a name the game's sources give, its corners drawn part of the way),
and for the rotation screen (its parameters part of the way); nothing in between where a scene cuts. In the
game's sources: the names, and `Game::smoothMotion`.

This step is the largest and the least sure. After the measurements and a first try on one corridor walk,
stop and put the findings and the choice to go on (or not) to the maintainer, with what is left and what it
would take.

Done when `smooth_motion` is offered, a walk and a turn in the dungeon recording show walls and floor part of
the way in each in-between picture (`--shot-every` at a large output, compared frame by frame), a scene cut
shows nothing in between, the check passes with it off, and `docs/SMOOTH_MOTION.md` says what was measured.
