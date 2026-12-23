# The launchers, for Windows and Linux

Part of [Shining the Holy Ark Recomp](../README.md).

One program, `Shining-the-Holy-Ark-Recomp-Windows-x64.exe` on Windows and `shining-the-holy-ark-recomp` on Linux, that
carries this repository's sources, has the game built from your own disc on your PC, and starts it. Nothing of the game
is in it. Since v0.1.1 it is the launcher the maintainer's recomps share, desmou/recomp-launcher (version 2,
GPL-3.0-only; [`src/recomp-launcher.txt`](../src/recomp-launcher.txt) records the commit), taken whole into
`src/recomp-launcher` by `scripts/update_launcher.py` and never edited here. What is this port's is
[`release/game.json`](../release/game.json): its names, colours, the title SHINING THE over HOLY ARK, the sidebar's
corner and stripes, the crystal over the night grid on the Home page, the icon, the Saturn's buttons on Controls and
the game's settings. The Saturn's part (how a Saturn game is built, started and set) is the shared launcher's
`consoles/saturn.json`.

## Building it

```sh
python release/package.py --fetch-windows-tools
```

builds from the committed files (it stops while a tracked file has changes) and writes
`dist/<version>-<sixteen digits>/`: `Shining-the-Holy-Ark-Recomp-Windows-x64.exe`,
`Shining-the-Holy-Ark-Recomp-v<version>-Windows-x64.zip` (the same program with `recomplauncher.json`, for
RecompLauncher), `Shining-the-Holy-Ark-Recomp-v<version>-Linux-x64.tar.gz` (the folder `Shining-the-Holy-Ark-Recomp/`
with the Linux program, `recomplauncher.json`, the Read me, the notes and the notices) and `SHA256SUMS`.
`--fetch-windows-tools` downloads the pinned LLVM-MinGW and WinSparkle the first time; the Linux program is
cross-compiled with the same clang against the Linux build-tool pack. `python release/package.py --help` lists the
rest. What each program carries is the files the profile names (`carried`: `scripts/`, `games/`, `satrecomp/` but its
Android part, `docs/`, `tools/dev.py`, `VERSION` and the documents), as Git keeps them; never a disc image, a save, an
archive or a program, nor a file over 2 MiB. `python release/package.py --check` checks without building, and
`python release/check_release.py dist/<folder>` checks a release folder as RecompLauncher would pick from it.

Then `python release/update_tools.py sign dist/<folder>` signs the update feed, with the private half of this
project's key (`%USERPROFILE%\.config\shining-the-holy-ark-recomp\update-signing.key`, kept outside the repository).

## What a player does

1. Starts the program, and chooses **Choose disc…**: the image of their Shining the Holy Ark (USA) Saturn disc, its
   `.cue` file with the `.bin` files beside it, or an `.iso`.
2. A downloaded launcher asks where it is to live: installed for this Windows user (with a Start menu shortcut), or
   portable (everything in a `Data` folder beside it).
3. Waits while the game is built: about six minutes on a fast PC once the build tools are there, most of it the game
   playing its input recording to find its code (`scripts/build_game.py`).
4. Clicks **Play**.

The first build needs the internet: for the build tools (one pinned pack, about 200 MB, checked against its SHA-256;
a copy of the same version another recomp project put on the PC is used instead), and for the sources of two small
libraries the toolkit's build fetches. About 1 GB of disk is used, most of it the tools. The disc image is only ever
read, and is needed every time the game is played.

## Where things are kept

| | Installed (Windows) | Portable | Linux, installed |
| --- | --- | --- | --- |
| The launcher | `%LOCALAPPDATA%\Programs\Shining the Holy Ark Recomp\<build>\Shining the Holy Ark Recomp.exe` | the program's folder | `~/.local/bin/shining-the-holy-ark-recomp` |
| Your files: `launcher.ini` (the disc, the window), `settings.ini` (the game's settings), `saves/` | `%APPDATA%\Shining the Holy Ark Recomp` | `Data` beside the program | `~/.local/share/shining-the-holy-ark-recomp` |
| What can be made again: `Installations/<16 digits>/MK-81306/` (the build), `Tools/`, `Source/`, `logs/` | `%LOCALAPPDATA%\Shining the Holy Ark Recomp` | `Data` | the same as your files |

An installed launcher records its folder and version under `HKCU\Software\Shining the Holy Ark Recomp`; it has no entry
in Windows' list of installed apps, and is removed by deleting its three folders and the Start menu shortcut (back up
`saves` first). The digits under `Installations` name what a build is made from (the setup scripts, the game's
sources, the toolkit, the recording, `VERSION`): a launcher made from other sources builds the game again, keeps the
previous build, and removes older ones.

The v0.1.0 launcher kept everything in `%LOCALAPPDATA%\Shining the Holy Ark Recomp` (Linux: `~/.local/share/Shining
the Holy Ark Recomp`), with the installed launcher alone in `%LOCALAPPDATA%\Programs\Shining the Holy Ark Recomp`. The
first start of v0.1.1 moves your files to their new place, leaves a link where the `saves` folder was, writes every
step to `logs\moved.log`, and says once where they went. Its Options page's widescreen moves into the game's
`settings.ini`, and its full screen choice becomes Window mode.

## The pages

- **Home**: Choose disc…, Build game or Play, whichever is next, and how far a build is.
- **Controls**: Rumble (Off, Low, Medium, High), Run-ahead (Off, 1 frame, 2 frames), Touch controls (Automatic, On,
  Off), and what each Saturn button is on a keyboard and on a gamepad.
- **Display**: Window mode (Windowed, Fullscreen, Borderless), Window size (2x to 6x), Scaling mode (Fit, Whole
  pixels, Stretch), Frame rate (Original, 60 or 120 fps: [SMOOTH_MOTION.md](SMOOTH_MOTION.md)), Aspect ratio
  (Original (4:3), Widescreen (16:9, experimental) or Square pixels: [WIDESCREEN.md](WIDESCREEN.md)), VSync, CRT
  output (Off, TV, Arcade monitor) and CRT screen (Auto, Main, Second, Third, Fourth).
- **Graphics**: Scaling filter (Sharp, Smooth, or one of RetroArch's shaders: CRT Geom, CRT Lottes, CRT Royale, CRT
  Guest, CRT Light, four kinds of scanlines, xBRZ, ScaleFX, Your own).
- **Interface**: FPS counter.
- **Build & updates**: Build again, Set up from disc…, Choose installation folder…, the log, the Read me, the version,
  and on Windows Check for Updates… and Check for launcher updates automatically.

Every setting is kept in the game's own `settings.ini`, so the launcher, the game's menu (Esc while playing) and
RecompLauncher show and change the same choice. Window mode is there too (an earlier launcher kept it in
`launcher.ini`); F11 and Alt+Enter switch it while playing, and keep it. Window size, CRT output and CRT screen take
effect when the game next starts. The keys and gamepads are set in the game's own menu.

## Settings in three places

Every setting a player can change is in three places, under the same name, choices and default: the game's menu, this
launcher and RecompLauncher (the shared launcher's `docs/RULES.md` and `docs/SETTINGS.md`), all three reading and
writing the same key of `settings.ini`. The menu's tabs are the standard's: the Saturn runtime gives each setting its
tab, name and choices (`satrecomp/port/settings_standard.cpp`), and the shared launcher's `consoles/saturn.json`
offers the same.

Window size's choices are written 2x to 6x, not 2× to 6×, in all three places: the menu's dot font has no ×, and
the standard (`docs/SETTINGS.md`) writes x then, alike in all three.

A `settings.ini` from an earlier version is read into today's keys once, by the launcher (the profile's `moves`) and
by the game as it starts: Scaling's Whole pixels and Picture shape's whole window become Scaling mode, Scaling's
Smooth and the Shader become Scaling filter, Picture shape's square pixels become Aspect ratio's Square pixels, and
Full screen as borderless becomes Window mode's Borderless. `launcher.ini`'s `fullscreen` line becomes Window mode.

## Updates

The Windows launcher updates itself through [WinSparkle](https://github.com/vslavik/winsparkle) 0.9.4. Each release
from v0.1.1 on carries an update feed, `appcast.xml`, signed with this project's own Ed25519 key; the launcher checks
the feed and the program it names with the public half, [`release/update-public-key.txt`](../release/update-public-key.txt),
built into it. The v0.1.0 launcher had no key and cannot update itself: download v0.1.1 once, and start it; it offers
to take the installed one's place. A launcher RecompLauncher manages leaves its updates to RecompLauncher. On Linux,
download the new tarball and start the program in it: it offers to update the installed one.

## For RecompLauncher, and for scripts

```text
--prepare-content --game=DISC
--play [--game=DISC] [--windowed|--fullscreen|--borderless] [--window-size=2x|3x|4x|5x|6x] [--scaling-mode=fit|whole|stretch]
       [--smooth-motion=off|60|120] [--aspect=4:3|16:9|square] [--vsync=off|on] [--crt-output=off|tv|arcade]
       [--crt-screen=auto|main|second|third|fourth] [--rumble=off|low|medium|high] [--run-ahead=off|1|2]
       [--touch-controls=automatic|on|off]
       [--scaling-filter=sharp|smooth|crt-geom|crt-lottes|crt-royale|crt-guest|crt-light|scanlines-light|scanlines-strong|scanlines-ossc|scanlines-dark|xbrz|scalefx|your-own]
       [--fps-counter=off|on]
--verify
```

`--prepare-content` builds with no window and prints `progress <0..1> <text>` lines. `--play` starts the game and
waits for it; a disc given is for that start alone. A setting given to `--play` is written to the game's
`settings.ini` (the window for that start alone; the word `menu` RecompLauncher's earlier profile passed leaves it
as it is). `--verify` runs the built game's first 600 frames with no window. With `RECOMPLAUNCHER=1` or
`RECOMPLAUNCHER_DATA` set, the folder RecompLauncher names takes the place of both of yours.

[`recomplauncher.json`](../recomplauncher.json) tells [RecompLauncher](https://recomplauncher.com) all of this: what
to ask the player for (the Saturn disc), the setup step, how to start the game, where saves, settings and logs are,
and its settings (window, aspect ratio, smooth motion, scaling, VSync), each of the game's with In-game setting first.
It has no `dumps` entry (the disc's record for RecompLauncher's verified badge) yet: that is to be Redump's record of
the data track, checked against Redump itself. Its `prepare.done` names the folder a build is made in:
`python release/package.py --write-manifest` rewrites it when what a build is made from changes, and the packager
refuses to package while it is behind. The game is not in RecompLauncher's catalog yet;
[`release/launcher-catalogs.json`](../release/launcher-catalogs.json) records the patterns to ask for.

## Checks

`python -B -m unittest discover -s tests -p "test_*.py"` runs the shared launcher's checks of this game
(`tests/test_shared_launcher.py`): the copy of the launcher, the profile, `recomplauncher.json`, what the packages
carry, the release check and the update feed. The shared launcher's own tests (in its repository) build both
launchers for a made-up Saturn game and draw their pages.

Checked from the real 0.1.0 release, in test folders on Windows 11 and in WSL (Ubuntu 24.04). 0.1.0 has no
updater, so its players download 0.1.1 and open it. On Windows, with `dist/0.1.1-01900644ee02ec59` (shared launcher
5717763; the final package, 6ee7c72, differs only in the list of discs of a game that has several): a standard
installation that 0.1.0 had made and built, with a save, widescreen in `launcher.ini` and changed settings in the
game's `settings.ini`. The downloaded 0.1.1, opened with no arguments, asked to update it; on Yes the files moved to
`%APPDATA%` and `%LOCALAPPDATA%` with a link and `logs\moved.log`, the player told so; widescreen in `settings.ini`
beside the game's own settings; the save byte for byte; built again (918 s, with other builds running) and
`--verify` (the first 600 frames, every block run recompiled). A Portable folder, 0.1.1 copied over its program and
opened: its files left in place, built again (544 s), `--verify`. On Linux, with an earlier package of this version
(`dist/0.1.1-dfcf9cdaf02db5f6`, shared 2451b4c), the program opened from its download and answered Yes: the files
moved from `~/.local/share/Shining the Holy Ark Recomp` to `shining-the-holy-ark-recomp` with a link, the same
checks, built again (415 s), `--verify`. Not checked: a play past the first 600 frames with this launcher, with
sound, or with a controller.

Checked again with the final package (shared launcher cff15ae) on 2026-12-23, the same way. From the real 0.1.0 on
Windows, a standard installation (the download opened with no arguments, Yes) and a Portable folder (0.1.1 copied
over its program), each with full screen, widescreen and the earlier Scaling's smooth: the settings moved to the
standard's names (Window mode Fullscreen, Aspect ratio, Scaling filter Smooth), the save byte for byte, built again
(938 s with other builds running, and 470 s), `--verify`. On Linux the same (built again in 466 s). From empty
folders: RecompLauncher's setup (16.3 min with other builds running, with the build tools this PC keeps for every
recomp) and a Portable setup with those hidden, so that it downloaded them from their publisher (8.5 min), each
`--verify`.

## Not there yet

- The Windows program is not signed (Windows SmartScreen may warn about it).
- A `.chd` image is refused by the setup's disc check, though the game itself reads one.
- The game program is not a Unicode program, so Windows gives it its paths in the PC's code page for such programs.
  Accented letters in a folder's name are fine on a Western PC. With letters that code page lacks, the disc image is
  given to the game by its folder's short name, where the drive keeps short names, and refused with a message where
  it does not.
- No entry in Windows' list of installed apps: an installed launcher is removed by hand (above).
