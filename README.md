# Shining the Holy Ark Recomp

[![GitHub stars](https://img.shields.io/github/stars/desmou/STHARecomp?style=flat)](https://github.com/desmou/STHARecomp)
[![Windows and Linux preview](https://img.shields.io/github/v/release/desmou/STHARecomp?label=Windows%20%26%20Linux%20preview&color=blue)](https://github.com/desmou/STHARecomp/releases/latest)
[![GPL-3.0-only](https://img.shields.io/badge/license-GPL--3.0--only-blue)](LICENSE)
[![CI](https://github.com/desmou/STHARecomp/actions/workflows/ci.yml/badge.svg)](https://github.com/desmou/STHARecomp/actions/workflows/ci.yml)

An unofficial native PC port, in progress, of the Sega Saturn game *Shining the Holy Ark* (USA, 1997),
made by static recompilation on [satrecomp](https://github.com/tmcleroy/satrecomp). The game's SH-2
code is translated to C++ ahead of time and runs on satrecomp's own machine: no emulator and no BIOS
image is part of the port.

> **An early preview, built on your own computer.** The game starts, its movies and title run, a new
> game begins, and the opening's scenes, the first mine and the fight with Rodi play on translated
> code, checked in runs with no window; towns and everything after the first mines have not been
> looked at. Widescreen is experimental. No game is downloaded: on Windows and Linux,
> [the launcher](https://github.com/desmou/STHARecomp/releases/latest) builds the port on your own
> computer from this source and your own disc; elsewhere you build it yourself
> ([Building](#building)). See [Status](#status) for what is wrong and what has not been looked at.

**No game files are included.** You need a disc image you made from your own *Shining the Holy Ark*
(USA) Saturn disc. This project cannot help you find game files.

## What the port adds

Each can be turned off. With everything off the game runs as it did on the Saturn.

- **Rumble.** The Saturn's pad had no motor, so this is new: in battle, a gamepad that can rumble shakes
  when a party member is hurt, harder when one is knocked out, with a tap when an enemy is destroyed, and
  long when a boss is beaten ([docs/RUMBLE.md](docs/RUMBLE.md)). High by default; Rumble on the Controls
  tab makes it Medium, Low or Off.
- **Widescreen (experimental).** The dungeons, the battles and the 3D scenes fill a 16:9 picture, with
  more of them at the sides; the windows, the party's status and the menus stay in the middle, and the
  title and the movies keep to 4:3. Off by default: Aspect ratio on the Display tab, or `--widescreen`.
  Parts of the game were never made to be seen at the sides: [docs/WIDESCREEN.md](docs/WIDESCREEN.md).
- **Smooth motion.** The 3D at 60 pictures a second, or 120 for a screen of 120 Hz or more, from the
  game's 30: the game itself draws the pictures in between, with the camera part of the way, so walking,
  turning and the battles' camera go smoothly. Original by default: Frame rate on the Display tab. What
  moves by itself still moves at 30, and so do the far mountains outdoors:
  [docs/SMOOTH_MOTION.md](docs/SMOOTH_MOTION.md).
- **FPS counter.** Three rates in the picture's top left corner, over the last second: the pictures
  sent to the screen (FPS, amber), the Saturn's frames (GAME, green, 60 at full speed) and how many of
  the pictures were new (NEW, blue): 30 in the 3D without smooth motion, 60 or 120 with it while the
  camera moves. Off by default: FPS counter on the Interface tab.

## Settings

Every setting is in three places, under the same name, with the same choices and default: the launcher's
tabs, the game's menu (Esc while playing) and RecompLauncher's settings. A change takes effect at once,
but Window size, CRT output and CRT screen take effect when the game next starts.

| Tab | Settings |
| --- | --- |
| Controls | Rumble (Off, Low, Medium, High), Run-ahead, Touch controls |
| Display | Window mode (Windowed, Fullscreen, Borderless), Window size (2x to 6x), Scaling mode (Fit, Whole pixels, Stretch), Frame rate (Original, 60 or 120 fps), Aspect ratio (Original (4:3), Widescreen (16:9, experimental), Square pixels), VSync, CRT output, CRT screen |
| Graphics | Scaling filter (Sharp, Smooth, CRT and scanline shaders, xBRZ, ScaleFX, your own) |
| Interface | FPS counter |

Window size counts times the Saturn's 240 lines, written 2x to 6x: the menu's letters have no ×,
and the standard writes x then.

## The disc

| Header field | Value |
| --- | --- |
| Product number | `MK-81306` |
| Version | `V1.003` |
| Release date | `19970521` |
| Area | `U` |
| Tracks | track 1 data (MODE1/2352), track 2 audio |

Other releases (Japan's and Europe's) are not what this is made from and have not been tried.

## Status

Seen in runs with no window, driven by the input recording in `games/holyark/movies/`. Nobody has
played it in a window or listened to it yet.

| | |
| --- | --- |
| Start-up | Starts with no BIOS image; reads the disc's files and the program's overlays as the game loads them. |
| Movies | The Sonic! Software Planning logo, the opening movie and the movie in the opening's scenes play, with sound. |
| Title and new game | The title screen, the message for a new game and the name entry look right. |
| The game | The opening's 3D scenes and their talk play, then the first mine in the first-person view: walking, turning, looking at what is ahead, the menu and the party's status; then the first battle, with Rodi: its menus, attacks, spells and their effects, damage, knock-outs, won. |
| Translation | Every block those runs reach is translated; the toolkit's check finds the translated code and the interpreter the same for all 39,300 frames of the recording, and two runs alike. |
| Sound | Music and sound effects come out (the game's own sound driver, on the 68000) through the movies, the title and the mine, at a steady level with nothing clipped. Not listened to. |
| Picture | The scenes drawn by the graphics card at twice the resolution look as they do in the original-resolution picture. |
| Widescreen | **Experimental**, off by default. The 3D view fills a 16:9 picture, compared frame by frame with the 4:3 one over the recording and six random battles in runs with no window; the battles' rooms end at the sides, and more is in [docs/WIDESCREEN.md](docs/WIDESCREEN.md#known-issues). Not played by hand. |
| Smooth motion | Off by default; 60 or 120 a second. Measured in pictures written to files: every picture in between of a walk, a turn and the battles' camera is the game's own drawing with the camera part of the way, and there are none at cuts, in the menus or where nothing moved. The far mountains outdoors still step at 30. Not yet watched on a real screen: [docs/SMOOTH_MOTION.md](docs/SMOOTH_MOTION.md). |
| FPS counter | Off by default. Checked in a hidden window, the camera turning for over a second: NEW read 29.9, 59.8 and 80.7 with smooth motion off, at 60 and at 120 (at 120, twice GAME), and GAME 0 while paused; drawn on the pictures in between too, through a shader, and with the software renderer (FPS and GAME only). With it off, the pictures are byte for byte as before. |
| Rumble | On by default, and can be turned off. Each moment (hurt, knocked out, an enemy destroyed, a boss beaten) read from everyone's life once a frame in battle, and checked in runs with no window: the fight with Rodi in the recording, and random battles in the mine below. Not yet felt on a real gamepad. Only Rodi is known as a boss so far. |

What the toolkit needed for this game, and has now (`satrecomp/COMMIT`):

- The CD drive's "set filter range" command, which the game's movie player gives before each movie
  (without it the game waited for ever after "Now Loading").
- Mosaic of 1 by 1 dots, which the game leaves switched on for its 3D floor and a background layer,
  no longer counted as left undone (it changes nothing).
- Widescreen for a 3D view drawn inside a clipping rectangle a few dots in from the picture's sides
  (`Game::wideViewClip`): the rectangle and the sky's window widened with the picture, the sprite the
  game clears the picture with stretched over it, and the rest of the VDP1's work kept to 4:3.
- Smooth motion drawn by the game itself (`Game::betweenRuns`): after a frame in which the VDP1 drew
  a picture, the frames that made it run again from a copy of the machine, with the game's camera
  part of the way; what the VDP1 draws then is shown in between, and the machine is put back.
- An FPS counter (the menu's Interface tab), and the readout drawn on the pictures in between as well, so that a
  note on the screen (or the counter) no longer stops smooth motion.

Rumble, widescreen, smooth motion and the FPS counter are made: [docs/ENHANCEMENTS.md](docs/ENHANCEMENTS.md)
says how each was made and checked, and what is left open.

Not looked at yet: random battles (beyond a few won in runs of our own in the mine below the first),
towns, every dungeon after the first, the other bosses, saves, the CD audio track. The graphics card leaves out
some of the VDP1's drawing modes that the game asks for (shadow, half transparency): where they show,
if anywhere, is not known yet.

## The launcher

`python release/package.py` makes one program for Windows and one for Linux that carry this
repository's sources, build the game from your own disc on your PC (in about six minutes, with the
build tools they download once), and start it: [docs/LAUNCHER.md](docs/LAUNCHER.md). They are what a
[release](https://github.com/desmou/STHARecomp/releases) holds, with `recomplauncher.json` for
[RecompLauncher](https://recomplauncher.com). The
setup they run is `scripts/prepare_windows.ps1` or `scripts/prepare_linux.sh`, which bring the build
tools and run `scripts/build_game.py`:

```sh
scripts\prepare_windows.cmd --game "D:\Discs\Shining the Holy Ark (USA).cue" --build-root "D:\Games\HolyArk"
scripts/prepare_linux.sh --game "/path/to/Shining the Holy Ark (USA).cue" --build-root ~/Games/HolyArk
```

## Building

You need CMake, Ninja, Python 3, a GCC or clang C++20 compiler (MinGW-w64 on Windows; not MSVC),
SDL 3 and zlib. Tell the build where your disc image is, in a file `local.mk` that git ignores:

```make
DISC = C:/path/to/Shining the Holy Ark (USA).cue
```

A fresh tree has no translated code, because that is made from your disc. The first build runs
everything in the interpreter; running it records the code that runs, and the next build has that
translated. Code that no run reached still runs, in the interpreter.

Without make (plain Windows), `tools/dev.py` does all of it, and then builds the toolkit's launcher
(your disc image, settings, controllers, Play):

```sh
python tools/dev.py prepare
python tools/dev.py launcher
```

or step by step:

```sh
python tools/dev.py build
python tools/dev.py record -- --headless --frames 39300 --movie games/holyark/movies/title_and_opening.txt
python tools/dev.py build
python tools/dev.py check 9000 games/holyark/movies/title_and_opening.txt
python tools/dev.py run
```

With make (Linux, macOS, MSYS2):

```sh
make                                          # build/holyark/holyark (interpreter only at first)
make record ARGS="--headless --frames 39300 --movie games/holyark/movies/title_and_opening.txt"
make                                          # translate what was recorded, and rebuild
make check FRAMES=9000 MOVIE=games/holyark/movies/title_and_opening.txt
make run                                      # play, in a window
```

Generated files go to `work/holyark/` (the block database, the translated C++, saves) and builds
to `build/holyark/`. Both are made from the game and are never committed.

## Layout

| Path | What |
| --- | --- |
| `games/holyark/` | `game.cfg` (the disc this is made from), `src/` (what the port has of its own) and `movies/` (input recordings for recording code and for the checks) |
| `satrecomp/` | A copy of the toolkit, made by its `tools/sync-toolkit.sh`. Never changed here: changes go to the toolkit's own repository and are copied in. `satrecomp/COMMIT` says which commit it is. |
| `tools/dev.py` | The build steps for a system without make |
| `tools/audit.sh` | Checks that nothing from the game is committed |
| `scripts/` | A player's setup: the build tools, then the build from the disc (`build_game.py`) |
| `release/` | This game's part of the launchers (`game.json`: its names, colours, pictures and settings), `package.py`, which makes them, the release checks, the notes and the update key's public half |
| `src/recomp-launcher/` | The shared launcher, taken whole by `scripts/update_launcher.py` (`src/recomp-launcher.txt` records the commit). Never changed here. |
| `tests/` | The shared launcher's checks of this game |
| `recomplauncher.json` | What RecompLauncher needs to know to set the game up and start it |

## License

GPL-3.0-only (see [LICENSE](LICENSE)); third-party code is listed in
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

This project is not affiliated with, endorsed by or sponsored by Sega or Camelot. *Shining the Holy
Ark* and *Sega Saturn* are trademarks of Sega. Developed with AI assistance (Claude).
