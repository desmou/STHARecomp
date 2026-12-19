# Enhancements: rumble, widescreen, smooth motion

Part of [Shining the Holy Ark Recomp](../README.md). The plan for the three things the port is to add of
its own, as [Mega Man 8 Recomp](https://github.com/desmou/MM8Recomp) added them to that game, taken one at a
time in the order below. Each step says what is there to build on, what has to be found out about the game,
what is to be made, and when it is done. This file is kept up to date as the work goes: the table below says
where each step is, and a step's own section gets what was found. Step 4, an FPS counter, was asked for
after the three.

| Step | What | State |
| --- | --- | --- |
| 0 | Battles (and a town) in an input recording | Stopped: the battles are in; a town would double the setup (question below) |
| 1 | Rumble | Done |
| 2 | Widescreen (experimental) | Done (a town not seen: none is in a recording) |
| 3 | Smooth motion: 60 and 120 and more | Done: 60 and 120 a second, drawn by the game ([SMOOTH_MOTION.md](SMOOTH_MOTION.md)); the far mountains outdoors step at 30 a second (question under part 4); 180 and 240 a second left out (the maintainer's choice) |
| 4 | FPS counter | Done |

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
  Display page and in RecompLauncher's settings; rumble in the game's own menu, on unless turned off). A change
  to the game's sources or to a recording changes the name of a build: `python release/package.py --check`
  then says what `prepare.done` in `recomplauncher.json` must become (`--write-manifest` writes it).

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

### Found so far

- **The way to the first battle.** From where the opening recording ends (frame 27000, in the first mine),
  the soldier who guards the way north lets the party past with no need to speak to the other two first.
  North of him, through the light, is an eight-sided brick room; its east passage and one step north is Rodi,
  whose talk (about 2500 frames with A every 30) ends in his fight at about frame 31070. The scenes are timed:
  A, B, C and Start all reach each scene's next part on the same frame, so they cannot be hurried.
- **The fight with Rodi** can be won with what the party has: Arthur and Melody fight, Forte casts Blaze;
  Melody can Heal. Won so, it has attacks, spells, damage taken, party members knocked out and a boss
  beaten. Lost, the story goes on the same.
- **After it**, about 22000 frames of scenes (the escape pod, the Spirits, a vision) end in the mine below
  (map `M512.MDX`), where the party (Arthur, Melody, Rodi) can move again at about frame 62600. Its east part
  is closed by rubble; the way on is west from the square where the corridor turns south-west, then east
  again a level down, with random battles (enemy pictures `X5COMB00.CHR`, `X5COMB01.CHR`) from then on.
- **A sure sign of a battle:** the byte at `0x0601F707` is 1 from a battle's first screen until its last
  words are gone, and 0 on the map, in menus and in scenes. Found by comparing memory in battles, on the map
  and in scenes; the main program sets it at `0x06015B54` and clears it at `0x06015DF0`.
- **Life:** each character's record (0xCC bytes from `0x060207B0`: 0 Arthur, 1 Melody, 2 Rodi, 5 Forte; 8 the
  boss Rodi in his fight) has life and magic points in its first two words. In a battle, `0x060CBD70` has
  12 bytes for each place, life first: 0 to 7 the characters, 8 and on the enemies.
- **The cost:** the setup plays the recording at about 180 frames a second on this PC (the hardware's
  emulation is most of it: over the same 3000 frames of the mine, translated code took 15.6 s and the
  interpreter 20.1 s), so every 10000 frames add about a minute. The first mine's end is frame 27000, the end
  of Rodi's fight 38891, the mine below about 62600.
- **The mine below** was explored by a program that walks the grid and fights what it meets (78 squares, five
  random battles, all won, the party worn down with no healing and Melody knocked out) without finding its
  way out; the first town, Desire Village, is beyond it. A recording to the village would be 90000 frames or
  more.

### Made

- `games/holyark/movies/title_and_opening.txt` carried on from frame 27000 to 39300: straight to Rodi, his
  talk, his fight won (from frame 31089 to 38891), and the start of the scenes after it. Its first 27000
  frames are as they were, so `check 27000` means what it did. `RECORDINGS` in `tools/dev.py` plays it for
  39300 frames; README's record commands say so.
- Its code recorded and translated: 2722 more blocks (14979 in all). Over the whole recording `--stats` says
  `found this run 0`, `interpreted 0 (0.00%)`: the battle runs translated.
- A setup from nothing plays it in 215 s on this PC (interpreter only, recording blocks), so the launcher's
  "about five minutes" still holds.
- `games/holyark/src/holyark.h`, with the party, the battle flag and the battle's life table above.
- Contact sheets of the battle (every 300 frames from 31050) show the party's status, the menus, Blaze,
  Rodi's attacks, the messages and the knock-outs as they should be.

### Stopped: the town

The battles are in the recording; a town is not. Desire Village is past the 22000 frames of scenes after the
fight and a mine of random battles whose way out has not been found yet, so a recording that reaches it would
be 90000 frames or more and the setup about nine minutes instead of four, against "kept to a few minutes"
above. **Question for the maintainer:** should the setup's recording go on to the village (a setup of about
nine minutes, towns translated for everyone), or stop where it does now, with the mine below, its random
battles and the village in a second recording that the setup does not play (tests and `check` only; their
code runs in the interpreter for players, which costs little, as above)? The second is the recommendation.
Until then the later steps test towns and random battles from save states made with such a second recording.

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

### Found

- **Everyone's life** is the first word of each character's record (`kCharacters`, `0xCC` bytes each),
  the same place for the party (records 0 to 7) and, in a battle, for its enemies (records 8 to 15, one
  a place, kind `0xFFFF` for a place no enemy has). The battle's own table at `0x060CBD70` has the same
  numbers but is cleared when a battle ends; the records are not, so only a battle's frames are read.
- **A battle is on** while `kInBattle` (`0x0601F707`, step 0) is 1. It turns 1 a frame or two after the
  enemies' records are set, so a new battle's enemies are never taken for a change.
- **A boss's fight** could not be told from another by anything general. Compared byte by byte, Rodi's
  fight and two random battles differ in many places, and none of them stood out as "a boss" rather
  than "this map" or "this enemy". What does tell them apart is the enemy's kind, the word at `+0x1C` of
  its record: `0x65` for Rodi, and 0, 3 and 9 for the mine's other enemies. So `kBossKinds` names each
  boss as it is met. A boss not named there gives the tap for an enemy destroyed, never a wrong strong
  shake.
- **Registered twice.** The toolkit calls `RegisterGame` again when a game lifts no routines, so the
  first `Game::frame` chain called itself (a stack overflow in the first frame). `RegisterRumble` now
  does nothing the second time.

### Made

- `games/holyark/src/rumble.cpp`, registered from `game.cpp` after the setup's frame count, which it
  chains. `parts.h` lists it. Its addresses are in `holyark.h`.
- `STHA_RUMBLE_LOG=1` prints each moment with its frame and the record whose life went down (with Rumble
  off as well: what would have shaken).
- `docs/RUMBLE.md`, and a "What the port adds" list in the README with Rumble on it. The launchers need
  nothing: RecompLauncher takes the features from `--list-features`, and rumble is in the game's own
  menu (Controls), as in Mega Man 8.

### Checked

In runs with no window and no sound, with `STHA_RUMBLE_LOG=1` and `SATRECOMP_RUMBLE_LOG=1`:

- `--list-features` lists `rumble` on the Controls page, On at first.
- The recording, from power-on, 39300 frames: seven moments, all inside the fight (frames 31089 to
  38891). Forte is hurt (14 to 8) and knocked out; Arthur is hurt twice (19 to 14, 14 to 4) and knocked
  out; Melody is hurt (15 to 5); Rodi is beaten (2 to 0, 1.2 s). Nothing shakes before or after the
  fight: not the scenes, not the mine, and not the party's life being restored after it.
- Random battles in the mine below (runs of our own from save states): 19 moments over six battles,
  each kind of the party's and six enemies destroyed (each a 50 ms tap). A member brought back shakes
  nothing. No two enemies were destroyed within 12 frames, so the tap's limit has not yet been seen at
  work.
- With `--features run_ahead=2`, the same moments and the same asks as without.
- With Rumble off (`--features rumble=1`), the same moments are logged and nothing is asked of the
  gamepad.
- A save state loaded mid-fight, from full life to Arthur and Forte knocked out and Rodi at 2: nothing
  shakes; the next real hit, 192 frames on, does.
- The check over the whole recording passes (the feature only reads memory).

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

### Found

- **Nothing is culled at the sides.** The 3D is drawn by the second CPU into polygon lists in work RAM
  (`kPolygonLists`), sent to the VDP1. Each drawing works out a view's centre and size from the clipping
  rectangle (the routine at `0x0600EC06`) and tests every vertex against it, but the test only marks
  vertices: a lift that widened that view (tried, then taken out) left the lists of a battle and a scene
  the same, polygon for polygon (172 and 126), and polygons wholly beyond the 4:3 picture are in them.
  Found with `SATRECOMP_WRITERS` (which code writes a range of memory) and the VDP1's command tables read
  from save states.
- **The view is a user clipping rectangle,** 8,16 to 343,223 of the 352 by 240 picture, not the picture's
  edges, so the toolkit's widescreen cut the 3D off at the 4:3 picture's sides. The windows, portraits,
  status and menus are drawn without it, as are pieces of windows the game parks beyond the picture's
  sides (they showed at the wide sides as green and gold scraps).
- **The sky** of the scenes outside the mine is a scroll screen in a VDP2 window as wide as the view.
- **The game clears the picture** each frame with a scaled sprite of one colour over all of it (0,0 to
  527,359), not with the VDP1's erase. Moved right with everything else it left the wide left side
  uncleared: old pictures (Rodi's sprite, over and over) stayed there in the fight. It showed only in runs
  from power-on, as a loaded state starts with a clean framebuffer.
- **The battles' rooms end** a little beyond the 4:3 picture's sides: no polygon covers the black there.
- **Where the HUD goes:** the party's status and the battle's command icons are windows across the middle
  of the picture, not gauges in its corners, so they stay in the middle; neither place was a close call.

### Made

- In the toolkit (clone, branch `stha`; `THIRD_PARTY_NOTICES.md`): `Game::wideViewClip`. A user clipping
  rectangle that close to the picture's sides is the game's view: it is widened with the picture and the
  frame shown wide; the VDP1's other work is clipped to the 4:3 picture, but for a cover of one colour that
  goes across all of it, which is stretched over the wide one; a VDP2 window as wide as the view is widened
  with it. Nothing changes for a game that does not set it (Mega Man 8).
- `games/holyark/src/widescreen.cpp` (marks it experimental, sets the view's margin), its findings in
  `holyark.h`, `docs/WIDESCREEN.md`, the README's list and status table.
- Widescreen on both launchers' Options page (`--aspect=16:9|4:3`, kept in `launcher.ini`), and Aspect
  ratio in `recomplauncher.json`'s Display group, as Mega Man 8 has them. The menu's Display page says
  "Widescreen (experimental)".

### Checked

In runs with no window and no sound, 4:3 and 16:9 from the same start, compared picture by picture
(contact sheets of the same frames side by side, and by program over every pair):

- The recording from power-on, every 300 frames: 112 frames wide, 19 in 4:3. The 4:3 ones (the logo,
  the movies, the title, the black between scenes) have black sides and are the 4:3 picture dot for dot.
- In the wide ones, inside the game's view, the picture is the 4:3 one dot for dot in every frame but
  where mesh is drawn (one dot over: the picture moves by an odd number of dots) and the long message bar
  stretched with the picture.
- The first mine, every second frame over a walk and two turns: the inside of the view is the 4:3 one in
  every frame, and the sides are no darker than the middle at any point: nothing comes in late.
- Six random battles in the mine below (save states of our own), every 150 frames: all wide, the corridor
  at the sides, the status and icons in the middle.
- With widescreen off, the new build's pictures are those of the build before it, and the check passes
  for the whole recording.
- Not seen: a town (none is in a recording: step 0).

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

### Measured

In runs with no window, from save states of the recording:

- **30 pictures a second, everywhere.** The VDP1 drew 291 times in 581 frames of a walk in the first
  mine, 299 in 600 frames later in the mine, 299 in 600 of the fight with Rodi, 300 in 600 of a 3D scene.
  Shot every frame over a step forward (frames 20991 to 21099), the picture changes on every other frame,
  36 times in a row while walking: every picture moves.
- **The walls, the floor and the ceiling are all the VDP1's polygons** (textured four-sided ones, drawn by
  the second CPU): the outlines of a walk's command list show all three.
- **A polygon cannot be told from one picture to the next by what the VDP1 is given.** The lists are sorted
  by depth and change in length and order as the view moves: two pictures of the walk have 109 and 125
  drawings, and only 23 of the first 109 are the same kind at the same place in the second. The commands
  hold the corners on the screen, the texture and the mode, nothing else: the depth the second CPU works
  out is not in them (their last word reads `0x5555` or 0), and the word that is free in a sprite is used
  for gouraud shading here.
- **The game's 3D code has more.** The second CPU's polygon writer (from `0x060103FE`) goes through each
  model's faces (12 bytes each, `r8`) and their vertices (`r7`), whose transformed records (16 bytes:
  depth at +12, the screen place at +20 and +24) the vertex transform (`0x06010250`) makes with the
  hardware divider; the view's centre is 168,104 and its size 336 by 208 (`GBR+0x94`, `GBR+0x330`). So the
  model, the face and each corner's depth are there while it draws, if a lift keeps them.
- **The toolkit's in-between pictures** move what a game names as a whole, by its local coordinates, and a
  frame in which the VDP1 did not swap gets no movement of the VDP1's work. At 30 pictures a second every
  other frame is one of those: as it is, smooth motion would move nothing of this game's 3D, at 60 Hz or
  at 120.

### First try: one corridor walk

Two pictures of the walk (frames 21022 and 21023 of the recording), each polygon of the newer one matched to
one of the older by texture, size and nearness, and drawn half way (outlines, compared by eye; a program of
our own, nothing in the port). Most of the corridor's walls come out half way, as they should. But 22 of
the 108 matches had a second candidate within 8 dots, and some were plainly wrong: the floor, ceiling and
wall pieces repeat the same texture, so a piece is taken for its neighbour, and half way it moves the wrong
way. 16 of the newer picture's polygons had no partner and would appear with no movement. Matching by what
is on the screen is not good enough: the names have to come from the game's 3D code, as planned.

### Stopped: what is left, and the choice

What it would take, in the order it would be done:

1. **Names, in the game's sources.** Find how the main CPU hands the second one its models (which model,
   which map square or character, which matrix) and lift the polygon writer so that each polygon carries
   a name that stays the same while it is seen: the model drawn and its face. And a way to give the names
   to the renderer beside the command table, as the commands have no room for them.
2. **In the toolkit, polygons whose corners move apart:** each quad matched by name to the picture
   before's and each corner drawn part of its own way, with what has no match drawn where it is.
3. **In the toolkit, in-between pictures across a frame with no new picture,** so that a game that makes
   30 pictures a second gets 60 at 60 Hz and 120 at 120 Hz: the newest picture shown a frame later than
   now (about 17 ms more delay), or guessed ahead.
4. Then the battles' and scenes' characters, the scene cuts (nothing in between), and the checks.

Another way is to skip the matching: keep each corner's depth (step 1, without names), and make an
in-between picture by projecting the newer picture's polygons again from the camera part of the way back.
Exact for the walls, floor and ceiling, which do not move; only near for the characters. It needs the
camera's place and facing from the game, and the toolkit work of steps 2 and 3 in another form.

Either way is new work in the toolkit and the game, larger than widescreen and rumble together: about five
to ten sessions like the ones these took, and the result is not sure (new polygons appearing at the view's
edges with no movement, polygons that cross in depth order changing places half way). The gain: the
dungeons, battles and scenes at 60 pictures a second instead of 30, on any screen.

**Question for the maintainer:** go on with smooth motion for this game, by names (the plan) or by
projecting again from the camera, or leave it out and keep the game at its 30 pictures a second, as on the
Saturn? The recommendation is to leave it out for now: the cost is high and the result unsure, and the game
plays as it was made at 30. If it goes on, projecting from the camera is the surer way.

### Going on: 60 and 120 and more

The maintainer chose to go on (2026-12-15): pictures at 60 a second and at 120 or more.

**Why the game makes 30, found then.** Each picture takes two vblanks by the game's design, not because of
the work: the main CPU's loop (`0x06014E40`) starts a picture (`0x060053EA`: the second CPU is set to draw the
scene, and the main CPU waits for a vblank, at which the vblank handler, `0x0600FB06`, swaps the VDP1's
framebuffers and sends the new list), runs one tick of the game (`0x06014B68`), and then waits for another
vblank (the byte at `0x0602B428`, counted up by `0x06016164`, at `0x06014EAC`). With four times the CPU time
(an overclock tried in the toolkit, then taken out) it still made 100 pictures in 200 frames. With the second
wait taken out (the interpreter running a changed copy of the program), it made 200 in 200, but the party
walked about twice as far for the same 70 frames of Up: **the game's logic is one tick a picture**, and
nothing scales it by the time that passed. Drawing at 60 would make the game run at double speed. So 60, like
120, has to come from pictures in between, made by the port.

**The way: the game draws its own in-between pictures.** That test also showed the game's drawing is cheap
enough to run twice a frame. An in-between picture at a fraction `t` of the way from picture `i-1` to picture
`i` is made by the game itself: from a copy of the machine at the moment picture `i`'s scene is set up, with
the camera put `t` of the way from picture `i-1`'s place and facing to picture `i`'s, the second CPU draws the
scene, its command list is kept, and the machine is put back. The walls, floor and ceiling come out exact
(perspective, polygons coming into view, the depth order: the game's own); things that move by themselves
are where picture `i` has them (they move 30 times a second, the camera 60 or 120). The toolkit's run-ahead
already copies, runs and puts back the machine, the renderer and the GPU's framebuffers (`Port::RunAhead`).
Matching polygons (tried, above) and projecting them again are not needed.

The plan, each part checked before the next:

1. **The camera (the game's sources).** Where the party's place and facing are kept (and their step and
   turn in progress), where the main CPU makes the view matrix from them, and the same for the battles'
   and the scenes' cameras. A lift there can give the camera another place in an in-between run. Checked
   by peeks over the recording's walk and turns, and a run with the camera moved half a step drawing the
   corridor half a step back.
2. **In-between runs (the toolkit).** `Game::betweenDraw` (or such): for each in-between picture, the
   machine copied at the picture's start, the game's hook told the fraction, run until the second CPU's
   list is done, the VDP1's commands kept for that picture, the machine put back. The in-between pictures'
   own framebuffers (they exist for smooth motion) are drawn from those lists; the VDP2 is as the frame
   has it. A frame with no new picture gets them too, so that 30 a second becomes 60 at 60 Hz, 120 at
   120 Hz, and as many as the screen shows (144, 240). The newest picture is shown a frame later than
   now (about 17 ms more delay), as with Mega Man 8's smooth motion.
3. **Cuts and stills.** No in-between where the camera jumps (a scene's cut, a door, a map change, the
   battle's start) or where nothing moved; menus and 2D screens unchanged.
4. **The battles and the scenes**: their cameras, the same way.
5. **Checks**: with the feature off the check passes and the pictures are as before; at `--output` 8x,
   a walk, a turn, a battle camera's swing and a scene cut, frame by frame, show the camera part of the
   way and nothing else changed; the time it takes per frame; `docs/SMOOTH_MOTION.md`; the feature
   offered as `smooth_motion` (as Mega Man 8's) on the launcher's Options page.

Estimate: the camera 1 to 2 sessions, the toolkit's in-between runs 2 to 4, cuts, battles and scenes 1 to 2.

### Part 1: the camera (done)

**Found.** The view is made from a handful of values, the same on the map, in the battles and in the scenes
(holyark.h, the camera). Once a picture the main CPU calls `0x0603EDA0` (from `0x0602E828`, at the end of the
routine that moves the map's objects), which makes the camera's matrix: a look from the eye (`0x060260A0`, x y z
in 16.16, y down) to the point looked at (`0x06026070`), with a roll (`0x06021874`), two more turns by mode
(`0x06021872`, `0x060262FC`) and a height (`0x060262B8`). It goes to `0x06046A00`, and the drawing takes the view
from there (`0x06040A64`). The call graphs of the walk, a scene (`s8900`), the mine with a message (`s24900`)
and the battle with Rodi (`s31100`) all have it once a picture. On the map the party is the first of the map's
64 objects (0x11C bytes each, place at +0x94, facing at +0xDC: `0x060219C4`, `0x06021A0C`), the eye 0x2A behind
it and the point looked at 0x26 ahead; a step is 160 (0xA0) in 9 pictures, eased (6, 12, 18, 24, 24, 24, 24, 24
and 4 a picture); a quarter turn 7 pictures, eased (frames 397 to 409 of the walk's recording). The game works
both points out again every picture, from the party; it keeps the picture before's in `0x06026040` and
`0x06026030`. In a battle the same eye and point looked at swing in to the enemy and back (frames 745 to 761 and
869 to 897 of `s31100`'s recording). A scene's inset view (a window with a view of its own, `s8900` frame 800)
has a camera of its own (a look-at from `0x0604562C`): for part 4. (Part 4 found that it has not: below.)

**Made.** `games/holyark/src/motion.cpp`: a lift on `0x0603EDA0` (address, size and hash in holyark.h) that
can put those values part of the way from the picture before's before the game makes the matrix, and returns
for the game's own routine to run. For now only a test uses it: `STHA_CAMERA_TEST=t` draws every picture with
the camera `t` of the way from the picture before's. Without it nothing is registered.

**Checked** (the recording's walk from `s20900`, shots every frame):

- `t=0` draws each picture as the one before was seen: frames 100 to 181 of the walk, 82 of 82 identical to
  the real run's picture one back (two frames back), while 72 of them differ from it in the real run.
- The turn: 28 of 34 identical; the other 6 differ only round a soldier walking down the corridor by himself
  (things that move on their own are where their own picture has them).
- The battle's swings: every frame is identical to the real picture one back, or differs only in a box round
  Rodi (his own animation, the slash's sparks); the room never.
- `t=0.5`: the sign at the corridor's end is between the real pictures' in every frame it grows (100 dots wide
  between 98 and 102, ... 165 between 154 and 173), and a sheet of the three shows the corridor half a picture
  back.
- The game plays the same: the party's place and facing, peeked every frame, are the same with `t=0`,
  `t=0.5` and without.

### Part 2: in-between runs (done)

**Found.** The VDP1's swap is asked for by the game's vblank handler, which runs just after a frame ends, so
a new picture can't be foreseen at a frame's start. So the port copies the machine before every frame (about
0.7 ms), and after a frame in which the VDP1 drew a picture it runs that picture's frames again. They start
from the copy taken before the frame in which the picture before was drawn, and go as far as the new drawing.
The camera of the picture drawn at the start of frame 102 is made in frame 100, and frame 102 already makes
the next one. So the game can't take "the last camera" in a run: it matches the camera made in a run with the
one made in the same frame when it counted. Running a picture's frames again costs about 2.1 frames' work
(4.8 to 7 ms on this computer, an i9-12900K). Restoring the copy costs 0.75 ms; nearly all the rest is the
CPUs. Skipping the scroll screens' drawing in those runs took a run from about 9 ms to about 7 ms.

**Made.** In the toolkit (branch `stha`, `3294aff`):

- `Game::betweenRuns`, `BetweenFraction()` and `FrameNumber()` in runtime/game.h.
- `Machine::Vdp1Drawings` and `RunToDraw`.
- `Renderer::TakeDrawing` and `SetDrawingOnly`.
- The GPU's pairs of framebuffers for pictures the game drew (`Gpu::SetGameDrawn`, `SetDrawings`, up to 7).
- `Port::BetweenRunsBefore` and `BetweenRunsAfter`: controls kept per frame, the runs, everything put back
  as run-ahead puts it back.
- The `smooth_motion` feature for such a game: Off, 60 a second, 120 a second.
- docs/VIDEO.md (Drawn by the game itself) and docs/FEATURES.md.

Mega Man 8 takes none of these paths. In the game, `motion.cpp` now always registers its lift. It keeps the
last 8 cameras with their frames, puts the camera part of the way in a run, and asks for pictures in between
while the last three cameras are not all the same.

**Checked** (shots every frame; each in-between picture compared with the camera test's, `STHA_CAMERA_TEST`,
at the same fraction, which part 1 checked against the real pictures):

| What | Pictures | In-between = camera test | Frame after = the game's own |
| --- | --- | --- | --- |
| The walk (`s20900`, frames 104 to 180), 60 a second | 36 new pictures | 36 of 36 (t = 0.5) | 36 of 36 |
| The walk, 120 a second | 36 | 36, 36 and 36 of 36 (t = 0.25, 0.5, 0.75) | 36 of 36 |
| The walk in widescreen (940 by 448), 60 and 120 | 36 | all identical, as above | 36 of 36 |
| The turn (frames 392 to 418, a soldier walking by himself), 60 and 120 | 11 | all identical | 11 of 11 |
| The battle camera's swing in (`s31100`, 743 to 765), 60 and 120 | 9 | all identical | 9 of 9 |
| The swing back (867 to 899), 60 and 120 | 15 | all identical | 15 of 15 |

- **Something new in every picture.** Over the walk, 72 of the 76 pictures shown at 60 a second differ from the
  one before, and 144 of 153 at 120 (36 of 76 without the feature). A sheet of eight pictures shown in a row at
  120, at an `--output` of 1920 by 1440, has the ENTER sign at the corridor's end a little larger in each.
- **The game plays the same.** The party's place, facing and step counter, peeked every frame for 600 frames,
  change on the same frames at every rate (Off, 60, 120, and 180 and 240 before they were taken out).
- **Off is as before.** The walk's 200 frames with the feature off are identical to the build before this part.
  The recording's check passes: "the interpreter and the translated code give the same state for 39300
  frames" and "two runs are the same for 39300 frames".
- **Mega Man 8 is the same.** Built against the toolkit before and after this part (its own sources and its
  generated code, in a folder apart) and run through its `opening_stage.txt` recording with its smooth motion
  at 120 and at 240, every shot is identical before and after: 9,099 of 9,099 at 120 (4,549 of them
  in-between pictures) and 18,197 of 18,197 at 240 (13,647).
- **What it costs** (the walk's 600 frames, no window, the best of two runs; this computer is an i9-12900K):
  4.6 ms a frame off, 7.3 at 60, 10.9 at 120, 14.1 at 180, 17.8 at 240. The camera moves in 194 of the 300
  pictures; while it moves that is about 9 ms of every 16.7 ms frame at 60, 14 at 120, 19 at 180 and 25 at
  240.

**180 and 240 a second: left out (the maintainer's choice, 2026-12-15).** The plan offered as many pictures as
the screen shows (144, 240), counting on the game's drawing being cheap enough to run twice a frame. 120 a
second runs it 1.5 times a frame, 180 runs it 2.5 times and 240 3.5 times. On this computer the game would slow
down at 180 and 240 whenever the camera moves (19 and 25 ms of work in a 16.7 ms frame), and on a slower one
sooner. Asked whether to keep 60 and 120 only, offer 180 and 240 for a very fast computer, or make as many as
each frame has time for, the maintainer chose 60 and 120 only. The toolkit can still make up to 7 pictures in
between, so it is a small change if that is ever wanted.

### Part 3: cuts and stills (done)

**Found.** Every camera the game made over the whole setup recording, logged (`STHA_CAMERA_LOG`): 17,088 of
them, from the opening's scenes to the mines and the battles, all in mode 0.

- **Ordinary moves are small.** From one picture's camera to the next, the eye and the point looked at go at
  most 24 (the walk's step: 160 in 9 pictures). The view turns at most 23.5 degrees (a quarter turn in 7
  pictures). The battles are fought in the corridor itself, and their camera's swings stay within these too.
- **Jumps are large.** There is one cut where the camera is made in every picture (frame 6040: 1,214 and 90
  degrees). There are three scene changes after which the game makes no camera for a while (31, 102 and 139
  frames), and the next camera is 1,160 to 5,854 away.
- **A picture's camera** is the last the game made before the frame the picture was drawn in. A camera made in
  that frame is the next picture's. A picture with no camera made since the picture before has none of its
  own: a picture of the 2D, or the same view drawn again.

**Made.**

- **In the game** (`motion.cpp`), a picture gets pictures in between only when its camera was made since the
  picture before, within 4 frames of the camera before it, and changed. The change must also be a move and not
  a jump: the eye and the point looked at at most 64, the view and the turns at most 45 degrees (well over
  ordinary moves, well under the jumps). In a run the camera is put part of the way only under the same rule.
- **In the toolkit** (`88dca50`), the port asks the game about every new picture, so the game always knows
  which picture is being drawn.
- **`STHA_CAMERA_LOG=path`** writes each camera and each picture's answer ("moved", "still", "cut", "no camera
  of its own"), for finding cuts.

**Checked** (shots every frame at 60 and at 120, against the run without the feature; a picture that gets
none must be the game's own on both its frames, every picture shown):

| Where | Pictures | Moved: in between shown | Moved: nothing to see | Still | Cut | No camera (of its own) | In between where none was wanted |
| --- | --- | --- | --- | --- | --- | --- | --- |
| The opening, recording 4500 to 7000 (60) | 1,158 | 197 | 321 | 497 | 4 | 139 | 0 |
| The opening, 4500 to 6800 (120) | 1,058 | 198 | 320 | 397 | 4 | 139 | 0 |
| The map change, 18000 to 18900 (60, and the same at 120) | 448 | 66 | 0 | 311 | 1 | 70 | 0 |

- At every cut and every scene change, the pictures shown are the game's own, so the cut is seen when it is
  seen without the feature.
- The walk (`s20900`) is still exact: at 60 and 120 every in-between picture is identical to the camera test's
  at the same fraction, and every frame's own picture to the game's (36 of 36 in each).
- Off is the Saturn: the recording's check passes ("the interpreter and the translated code give the same state
  for 39300 frames", "two runs are the same for 39300 frames").
- **Moving pictures with nothing in between to see (321 of them in the opening).** The opening's green grid
  and the new-game and name-entry screens over it are the VDP2's rotation screen, which the game turns with
  the camera. The VDP1 draws only the menus there, so the pictures drawn in between are the game's own. Nothing
  is wrong on the screen, but the runs there are work for nothing.

**Found: the VDP2's layers that follow the camera** (looked into in part 4, below). An in-between picture has the
VDP2's layers as the frame has them. Outdoors the game scrolls a background with the camera's turn: distant hills
on the horizon. In the map change's run, 39 of the 66 moving pictures are identical to the camera test (7 more
within 8 levels). The other 27 differ only in the horizon band (lines 187 to 308), where the hills show past the
3D, by up to 136 levels. In the opening's snowy scene a layer behind the ground differs by at most 6 levels. So
while turning outdoors, the hills move 30 times a second while the 3D moves at 60 or 120.

### Part 4: the battles and the scenes (done)

**Found.**

- **The battles have no camera of their own.** The corridor's eye and the point looked at swing in to the enemy
  and back through the same routine, once a picture. From recording frame 31100 to the end (the fight with Rodi
  and the mine's random battles, 18 stretches of moving camera) there is no jump: a battle starts and ends with
  a swing, not a cut, so part 3's rule gives the swings pictures in between all the way.
- **Nor has the scene's inset view.** The look-at at `0x0604562C` takes `0x06026040` and `0x06026030`, which are
  the main camera's eye and point looked at kept from the picture before (the same values two frames later). The
  inset window (`s8900`, frames 681 to 1100) is the VDP1's picture of a fixed view: from shot 701 to 1099 its sky
  and sea move 0 dots, and only the two people in it move, by themselves. The main camera is still while it is
  up, so it gets no pictures in between, as part 3's rule says.
- **The VDP2's layer that follows the camera.** Outdoors the sky and the far mountains are NBG1 (with it hidden
  they go, and nothing else does). The game sets its X scroll every other frame from the camera's turn: 1,024
  dots a whole turn (2.84 a degree; each step is the camera's turn three frames before it, times 2.84). It moves
  on the frames between the 3D's changes. So on the Saturn the mountains are a frame ahead of the 3D of the same
  camera. Indoors, NBG1 shows faintly behind the ground (at most 6 levels where it differs).

**Made.** Nothing new: the battles and the scenes use the camera of parts 1 to 3 as it is.

**Checked** (shots every frame at 60 and at 120, against the run without the feature and the camera tests at
0.25, 0.5 and 0.75):

| Where | Pictures | Moved: in between shown | Moved, the same on the screen | Still | No camera | In between where none was wanted | In between = camera test |
| --- | --- | --- | --- | --- | --- | --- | --- |
| The fight with Rodi, `s31100`, 1,000 frames (60) | 497 | 67 | 14 | 414 | 2 | 0 | 81 of 81 |
| The same (120) | 497 | 71 | 10 | 414 | 2 | 0 | 81, 81 and 77 of 81 |
| The mine's battles, recording 35000 to 36000 (60) | 498 | 44 | 10 | 442 | 2 | 0 | 54 of 54 |
| The same (120) | 498 | 48 | 6 | 442 | 2 | 0 | 54, 54 and 50 of 54 |
| The scene `s8900`, 620 frames (60 and 120) | 309 | 86 | 0 | 221 | 2 | 0 | 13 of 86 (NBG1: below) |
| The same, NBG1 hidden (60 and 120) | 309 | 86 | 0 | 221 | 2 | 0 | 86 of 86, each of the three at 120 |

- At 120, the third in-between picture (shown on the frame after the picture's first) has that frame's VDP2. Of
  the 8 that differ from the camera test, every dot that differs is one that frame changes by itself (from the
  frame before, in the run without the feature or in the camera test's): the next letters of a message (rows 315
  to 374), a fade, and flashes of the whole picture (a hit's red flash: 25 levels). That is the frame's own, as
  on the Saturn.
- "Moved, the same on the screen": the camera moved too little for any dot to change (the in-between picture is
  the camera test's, and that is the game's own).
- In a contact sheet of Rodi's swing in (pictures 748 to 752 at 60 and 120), the floor's edge and the
  corridor are part of the way in every in-between picture, and the party's gauge stays where it is.
- In the scene, with NBG1 there, the 73 in-between pictures that differ from the camera test differ only in the
  rows where NBG1 shows: a few dots along rows 308 to 334 indoors (up to 32 levels), and the horizon outdoors
  (rows 131 to 339; up to 13,025 dots and 144 levels in the pan from frame 384 to 490 and the rise from 560 to
  578). With NBG1 hidden every one is identical: the 3D is exact.
- Off is the Saturn: the recording's check passes again (39300 frames, both checks).

**Known: the mountains step 30 times a second.** An in-between picture has NBG1 where the frame has it, as part
2 planned ("the VDP2 is as the frame has it"). On the swap frame that is already the next picture's place, so
while the camera pans outdoors the 3D moves at 60 or 120 and the mountains at 30, as on the Saturn.

**Question for the maintainer: should the mountains move with the 3D?** Moving them only in the in-between
pictures does not work: they are a frame ahead of the 3D, so they would go back and forth. To move with the 3D,
with smooth motion on, NBG1 would be shown a frame later than the Saturn shows it, in every picture: in step
with the 3D, and part of the way in the pictures in between. That changes the game's own pictures with the
feature on (the sky a sixtieth of a second later; nothing with it off). The toolkit can already shift a layer's
rows part of the way (Mega Man 8's smooth motion does). The work: the game says which layer follows the camera
(NBG1, in 3D scenes) and the in-between pictures the game draws get that shift, about one session. The
recommendation is to do it, after this plan, as a step of its own. Until then the mountains stay as they are.

### Part 5: checks and docs (done)

**Checked.**

- **Off is as before.** The recording's check passes (39300 frames, both checks). From the same saved
  states, 1,920 frames with the feature off are byte for byte what the build from before part 2 (`4dbeda5`,
  built in a scratch worktree) draws: the walk 300 of 300, the fight with Rodi 1,000 of 1,000, the scene
  `s8900` 620 of 620. In the port, with the feature off nothing is copied, run again or asked of the game.
- **At 8 pixels a dot** (`--output 2816x1792`, from states saved a few frames before): a step of the walk, a
  turn and Rodi's swing, the five pictures from one of the game's pictures to the next (its own, a quarter,
  half and three quarters of the way, the next of its own). Each is part of the way: the sign at the end of
  the corridor comes nearer in steady steps, a pillar's edge crosses the picture at 0, 42, 173, 302 and 456
  pixels, and a beam goes from 220 to 218, 213, 210 and 209. In each of the three, 60's picture in between is
  120's second, the frame after is the game's own at both rates, and the five pictures all differ.
- **The scene cuts.** Every camera jump in the recording (the cut at frame 6040 and the three scene changes
  at 5065, 5984 and 18643) comes while the screen is black: the game fades out first. At each, the game's own
  pictures are shown on every frame at 60 and at 120 (part 3). A scene's moving camera is in part 4.
- **The time** (i9-12900K, no window, best of two):

  | Run | Off | 60 | 120 |
  | --- | --- | --- | --- |
  | The walk, 600 frames | 2,595 ms (4.3 a frame) | 3,966 ms (6.6) | 5,845 ms (9.7) |
  | The fight with Rodi, 1,000 frames | 4,285 ms (4.3) | 5,293 ms (5.3) | 6,182 ms (6.2) |

  Less than part 2 measured (60: 4,397 ms for the walk, 120: 6,572), now that still pictures get no runs.
- **The launcher.** Smooth motion on RecompLauncher's Options page (Display: In-game setting, Off, 60 a
  second, 120 a second), as Mega Man 8's but with this game's rates. Both launchers take
  `--smooth-motion=menu|off|60|120` and give the game `smooth_motion=0` to `2` for that start, as they do
  for scaling and VSync. `launcher/package.py`, run into a scratch folder, built both and its checks
  passed. The Windows launcher, run against an empty scratch data folder, takes each of the four and
  refuses another ("Unsupported Play option").

**Made.** `docs/SMOOTH_MOTION.md` (what it does, what was measured, the known issues), the README (what the
port adds, the status, the toolkit), `docs/LAUNCHER.md`, the launchers and `recomplauncher.json`.

## Step 4: an FPS counter

As the PS2 recomps have one (Mega Man X8 Recomp and the others on ps2-native-recomp): in the top left
corner, the pictures shown a second in amber and the game's own frames in green, over the last second and
written four times a second. Mega Man 8 Recomp has none.

### Found

- The two PS2 rates do not tell smooth motion on from off here. The port sends the screen a picture every
  frame, 60 a second, with or without it; with it at 60, every other one is a picture in between instead
  of the same picture again. So a third rate was needed: the new pictures.
- The toolkit's readout (the notes over the picture: paused, the speed, a state saved) was blended onto the
  frame's own picture only, and while one showed there were no pictures in between
  (`Gpu::Betweens()` gave none). A counter drawn as a readout would have stopped what it was there to show.

### Made

- **In the toolkit** (`satrecomp/COMMIT`): FPS counter on the Display page (`fps_counter`, Off or On, Off
  by default). Three lines on a dark panel: `FPS` (amber, the PS2 recomps' colour), the pictures sent to
  the screen; `GAME` (green), the Saturn's frames run; `NEW` (blue), how many of the pictures sent were new
  ones of the VDP1's, the game's own the first time each is shown and the pictures in between. The GPU
  counts those (`NewPicturesShown`); the frontend takes the rates over the last second and the readout
  draws them. With the software renderer there is no NEW. What the VDP2 alone changes (a film) is not
  counted as new.
- **The readout on the pictures in between:** each gets it as it is shown, so the counter and every note
  now leave smooth motion going; only the menu stops it. The features' texts say so.
- No launcher option: one more setting there was not worth it, and the menu's is kept from one start to
  the next.

### Checked

- **The rates** (hidden window, from the mine walk's saved state, the camera turning from frame 60 to 400,
  the counter read at frame 300):

  | Smooth motion | FPS | GAME | NEW |
  | --- | --- | --- | --- |
  | Off | 59.8 | 59.8 | 29.9 |
  | 60 a second | 59.8 | 59.8 | 59.8 |
  | 120 a second | 80.7 | 40.4 | 80.7 |

  NEW is half of GAME, all of it, and twice it, as it should be with every picture moving. A run at 60 with
  a picture written every frame had every picture differ from the one before, and a trace of the count
  had every one counted. Paused: FPS 120.0 (the same picture sent with the screen), GAME 0.0, NEW 0.0, the
  pause note beside it. Through a shader (CRT Geom) and with the software renderer the rates were right as
  well.
- **On the pictures in between:** the first picture in between at 120, written as it was shown, has the
  counter on it.
- **At 120 the game ran at two thirds of its speed** while the camera turned (GAME 40.4), in that hidden
  window. The build from before (the release's toolkit) did the same over the walk, and the counter cost
  nothing that could be measured: with it on, off, and before it, the pictures went up at 92 to 94 a
  second while walking and at 118 to 120 once standing still. It is in
  [SMOOTH_MOTION.md](SMOOTH_MOTION.md)'s known issues; a window that is seen is not yet timed.
- **Off is as before:** from the same saved state, 300 frames with smooth motion off and 300 at 120 (with
  their 300 pictures in between) are byte for byte what the build from before draws. The recording's check
  passes.

### Looked into: 120 at two thirds of the speed

Measured with timing added for the purpose (taken out again), in the hidden window, the camera turning, at
120 a second (i9-12900K, RTX 5080, a 120 Hz screen):

- **The frames take turns.** One frame's work is 4.5 ms; the next, in which the VDP1 drew a new picture,
  20.5 ms, of which the picture's three in-between runs are 16.5.
- **The waits.** In time with the screen, each picture waits for its own refresh (`DwmFlush`), and the next
  frame's work starts after the second. So a frame has one refresh (8.3 ms) for its work: the short one
  fits (16.7 ms a pass), the long one misses two refreshes (33 ms a pass). Two frames take 50 ms, 40 a
  second: the counter's GAME.
- **A run** (over 100 pictures, 300 runs): two whole frames of the game run again, 4.48 ms; loading the
  machine, 0.54; up to the drawing, 0.28; and once a picture, keeping and putting back the machine, 1.2.
  Of the machine's time in the runs, the two SH-2s are 60%, the sound (the 68000 and the SCSP) 35%, the
  VDP's phases 3.5%.
- **The runs cannot start later.** A picture's camera is made in the frame the picture before was drawn
  in, after that drawing, so the runs have to start where they do: runs started at the frame the picture is
  drawn in gave pictures without the camera part of the way (351 of 600 differed).
- **Pictures waiting in the GPU's queue** instead (`SATRECOMP_NO_REFRESH_WAIT=1`): in a hidden window
  nothing waits there, so the clock set the pace and the long frame still overran it (GAME 53.7). What a
  seen window does is not known.
- 60 keeps its full speed: one run a picture, and its frames are paced a frame at a time, not a refresh.
- **The runs without the sound** (the 68000 and the SCSP skipped while they run; their sound is thrown
  away as it is): every picture the same, own and in between, at 120 from the same saved states and input,
  5,040 of 5,040 (the turn 600, the walk 1,200, the fight with Rodi 2,000, the scene `s8900` 1,240). A
  picture's runs took 11.3 ms instead of 16.4 (the sound in them 9 ms instead of 487 over 300 runs), and
  GAME in the hidden window went from 39.0 to 46.9: a third less work, but not 60 on its own while each
  picture waits for its own refresh.

Not yet decided: whether and how to change this (the maintainer's choice).
