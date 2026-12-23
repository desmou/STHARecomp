# Smooth motion: 60 and 120 pictures a second

Part of [Shining the Holy Ark Recomp](../README.md).

Off unless asked for. The game draws its 3D 30 times a second, as it did on the Saturn. With
`--features smooth_motion=1`, or Frame rate's 60 fps on the Display tab of the launcher, of the menu
that Esc opens or of RecompLauncher, the game draws a picture in between each two, so the camera
moves 60 times a second. `smooth_motion=2` (120 fps) makes three in between, for 120 on a screen of
120 Hz or more:

```sh
python tools/dev.py run -- --features smooth_motion=1
```

To see it working, turn on FPS counter on the Interface tab (or add `fps_counter=1` to the features).
NEW, the third of its rates, counts the pictures that were new: 30 a second in the 3D with smooth
motion off, 60 or 120 with it while the camera moves, and back to 30 where it stands still. FPS is the
pictures sent to the screen, new or not, and GAME the Saturn's frames, 60 at full speed.

Nothing is guessed from the pictures, as a television's motion smoothing does. The game draws the
pictures in between itself, and the game itself runs exactly as before:

- **Why the game makes 30.** Each picture takes two vblanks by the game's design: the game's logic is
  one tick a picture, and nothing scales it by the time that passed. Drawing every vblank makes the
  party walk at twice the speed. So the extra pictures have to be made by the port
  ([docs/ENHANCEMENTS.md](ENHANCEMENTS.md), step 3).
- **Pictures in between, drawn by the game.** After a frame in which the VDP1 drew a new picture, the
  port runs the frames that made it again, from a copy of the machine taken before them, with the
  same buttons. Once a picture the game makes the camera's matrix (`0x0603EDA0`). In a run again,
  `games/holyark/src/motion.cpp` first puts the eye, the point looked at, the roll and the turns part
  of the way from the camera before. The port keeps what the VDP1 then draws, and puts the machine
  back. So the walls, the floor, the ceiling, the perspective and the polygons coming into view are the
  game's own. Things that move by themselves are where the new picture has them. The VDP2 (the
  messages, fades, the sky) is as the frame has it.
- **Only where the camera moved.** A picture gets pictures in between when its camera was made since
  the picture before, within 4 frames of the camera before it, and moved like a camera: the eye and the
  point looked at at most 64, the view and the turns at most 45 degrees. Over the 17,088 cameras of
  the setup's recording, ordinary moves are at most 24 and 23.5 degrees (a step is 160 in 9 pictures,
  a quarter turn 7 pictures). Its one cut is 1,214 and 90 degrees. At a cut, where nothing moved, and
  in the menus, the name entry and the other 2D screens, the game's own pictures are shown.
  `STHA_CAMERA_LOG=file` writes each camera and what each picture got.
- **Showing them.** The newest picture is shown a frame (1/60 s) later than without it, as Mega Man
  8's smooth motion does. At 60 a picture's first frame shows the one half way, its second the
  picture. At 120 each frame shows two: a quarter and half way, then three quarters and the picture.
  On a screen of that rate the pictures keep time with the screen.

What was measured (pictures written to files every frame and compared with the same run without the
feature, and with runs where the game itself draws every picture with the camera part of the way,
`STHA_CAMERA_TEST=t`):

- The walk, a turn and a battle's swings: every picture in between is identical to the camera test's
  at the same fraction, and every frame's own picture to the game's. For the walk that is 36 of 36 at
  60 and at 120, in widescreen too. For the turn it is 11 of 11, and for the swings 9 of 9 and 15 of 15.
- At 8 pixels a dot (`--output 2816x1792`), a step, a turn and a battle's swing are part of the way
  in each of the five pictures from one of the game's pictures to the next. The sign at the end of the
  corridor comes nearer in steady steps. A pillar's edge crosses the picture at 0, 42, 173, 302 and 456
  pixels, and a beam goes from 220 to 218, 213, 210 and 209.
- No picture in between where none was wanted, over 2,910 pictures at 60 (and 2,810 of them at 120):
  the opening's scenes and menus (1,158), a map change (448), the fight with Rodi and the mine's
  battles (995), and a scene with an outdoor pan (309). At every cut and every scene change the game's
  own pictures are shown on every frame. Every cut in the recording comes while the screen is black.
- The battles: 135 moving pictures, every one identical to the camera test at 60. At 120, the third
  picture differs where the frame itself brings something new (a message's next letters, a fade, a
  hit's flash), as on the Saturn.
- With it off the toolkit's check passes for the recording's 39,300 frames. 1,920 frames of the walk,
  a battle and a scene are byte for byte what the port drew before any of this.
- Mega Man 8, which does not use it, is unchanged: 9,099 of 9,099 frames identical with its own
  smooth motion at 120, and 18,197 of 18,197 at 240.
- The time (an i9-12900K, no window), with the picture drawn: over 600 frames of the walk, 4.3 ms a
  frame off, 6.6 at 60 and 9.7 at 120; over 1,000 frames of the battle, 4.3, 5.3 and 6.2. While the
  camera moves it is about 9 ms a frame at 60 and 14 at 120. A frame lasts 16.7 ms.

What it does not do, and what is not known:

- **The far mountains step 30 times a second.** Outdoors the sky and the distant mountains are a VDP2
  layer (NBG1) that the game scrolls with the camera's turn, a frame ahead of the 3D. In a picture in
  between it is where the frame has it, so while the camera pans outdoors the mountains step at 30 a
  second and the 3D moves at 60 or 120. Indoors the same layer shows faintly behind the ground. Moving
  it with the 3D would show it a frame later than the Saturn does; that is a question for the
  maintainer ([docs/ENHANCEMENTS.md](ENHANCEMENTS.md), step 3, part 4).
- Things that move by themselves (the people, the enemies, the spells' effects) move at the game's 30.
- What is seen is a frame (1/60 s) later than without it.
- Each picture in between is the game's frames run again: 120 needs a fast computer. In a hidden window
  (i9-12900K, a 120 Hz screen), the game kept its full speed at 60, but at 120 it ran at about two thirds
  of it while the camera turned (GAME 40 on the FPS counter) and at full speed again once it stood still;
  the build from before the counter did the same. Why: a picture's three runs at 120 take 17 ms, all in
  the frame in which the game drew it, so that frame takes 21 ms of work and the next 4.5. In time with a
  120 Hz screen each picture waits for its own refresh, so a frame's work has to fit in one refresh (8.3
  ms): the long frame misses two, and two frames take six refreshes instead of four. The work itself (26
  ms for two frames) is less than the screen's 33, so it is the timing more than the work; what to do
  about it is open ([ENHANCEMENTS.md](ENHANCEMENTS.md), step 4). A window that is seen is not yet timed.
  In the opening's
  name entry and new-game screens the game makes a camera for the moving grid behind them (a VDP2
  layer). The runs made there draw the same menus again, which changes nothing on the screen but takes
  the time.
- Not with run-ahead, not while going a frame at a time or at another speed, and not while the menu is
  on the picture (a note or the FPS counter is drawn on the pictures in between too). It needs the
  graphics card's picture (`--video gpu`, the default in a window).
- By eye: not yet watched on a real screen at 60 or at 120, nor timed in a real window. Everything
  above was measured in pictures written to files.
- 180 and 240 a second were left out: the maintainer's choice.
