# Rumble

Part of [Shining the Holy Ark Recomp](../README.md).

The Saturn's pad had no motor, so the game never asks for this: it is added. High by default, for
a gamepad that can rumble; Rumble on the Controls tab of the launcher, of the menu that Esc opens
(or Start and Back together on a gamepad) or of RecompLauncher makes it Medium, Low or Off, and
`--features rumble=1` turns it off for one run.

It shakes only in battle:

| What happens | Rumble |
| --- | --- |
| A boss is beaten | Strong, 1.2 s |
| A party member is knocked out | Strong, 0.6 s |
| A party member is hurt | Medium, 0.15 to 0.25 s: longer and stronger the more of their life the hit took |
| An enemy is destroyed | A tap of the small motor, at most one every 12 frames (a group destroyed by one spell taps once) |

These are the strengths that Mega Man 7, V and 8 Recomp use, put to a game of turn-based battles.

## How it knows

Everything is read from the game's memory once a frame (`games/holyark/src/rumble.cpp`; the addresses
are in `games/holyark/src/holyark.h`):

- **A battle is on** while the byte at `0x0601F707` is 1. The game sets it as a battle's first
  picture is drawn and clears it as the battle ends. Outside battles nothing is watched, so the map,
  the menus and the scenes shake nothing.
- **Life.** Each character has a record of `0xCC` bytes from `0x060207B0`, with life as its first
  word: 0 to 7 are the party's, and in a battle 8 to 15 are its enemies. Only life going down counts.
  Healing, a member brought back and a new battle's enemies being set up shake nothing.
- **A boss** is told by the enemy's kind, the word at `+0x1C` of its record. Nothing else in a
  battle's memory has been found that tells a boss's fight from any other. So each boss is named in
  `kBossKinds` as it is met; so far that is only Rodi, in the first mine. Until a boss is named there,
  beating it is the tap for an enemy destroyed.
- **A saved state loaded** starts the watching again, so that the life it brings back is not taken
  for a hit. Frames run ahead (Run-ahead in the menu) are not watched.

## Checking it

`STHA_RUMBLE_LOG=1` prints each moment as it comes, with the frame and the record whose life went down.
With Rumble off, it prints what would have shaken. `SATRECOMP_RUMBLE_LOG=1` prints what is asked of
the gamepad. Over the recording in `games/holyark/movies/` (the fight with Rodi), and over runs of our
own through the random battles of the mine below, every kind of moment came where the table says,
and nothing outside battles. It has not yet been felt on a real gamepad.
