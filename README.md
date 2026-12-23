# LobotomizedQuake - An unofficial decompilation of Saturn Quake

**DISCLAIMER: Claude was used for this project. You have been warned.**

**Quake for the Sega Saturn, turned back into C code**, plus a mod that adds mouse look, a crosshair
and 60 fps.

The code compiles, with the original 1996 compiler, to exactly the same program as the one on the
**Quake (USA)** disc (Lobotomy Software, 1997, MK-081066, V1.019).

> **This is an unofficial fan project.** It is not affiliated with, endorsed by or sponsored by
> id Software, Lobotomy Software, Sega or any other rights holder. Quake and all other
> trademarks belong to their respective owners. No game files are provided: you need your own
> copy of the game.

## Status

| | |
|---|---|
| Game functions in C | 726 of 733 |
| Game code in C | 99.55% |
| Still in assembly | 7 small routines, mostly hand-written in assembly, and Sega's library code |
| Rebuilt program | identical to the original, byte for byte |

## Play it

You need Windows, your own disc image of Quake (USA) (`.cue` and `.bin` files), the
[Ymir](https://github.com/ymir-emu/Ymir/releases/latest) emulator (version 0.3.2 or newer; tested with 0.4.3 AVX2 version) and the BIOS from your own Saturn. Don't ask me where to get the game or BIOS files.

1. Unzip the player download, and copy your disc image into its `data` folder.
2. Move your whole Ymir folder into the `LobotomizedQuake` folder, with the BIOS in Ymir's `roms\ipl`.
3. Start `LobotomizedQuake.exe`.

Your disc image is never changed. The `README.txt` in the download also explains the few Ymir
settings for the mouse and for 60 fps.

The original game never draws more than 30 frames per second. The mod removes that limit, and with Ymir's
`SH2ClockFactor` set to 300 it runs at about 60. The game itself does not run faster, and monsters
still move at 30. So far this has only been tested in the first level.

| Control | What it does |
|---|---|
| Mouse | look around |
| Left, right mouse button | fire, jump |
| Mouse Wheel | next and previous weapon |
| W, S | walk forward and back |
| A, D | step left and right |
| Q, E | turn left and right |
| F or G | menu and pause |

Without a mouse in Ymir's Port 2, the original controls stay as they were.

## Work on it

You need Python 3, DOSBox Staging, the Cygnus 2.7 Saturn compiler and the game's own files; the
[building notes](docs/BUILDING.md) say where they go. From the folder that contains `LobotomizedQuake/`:

```
python -B LobotomizedQuake/tools/satbuild.py       # rebuild the original and check it (about 60 s)
python -B LobotomizedQuake/tools/buildmod.py       # build the mod
python -B LobotomizedQuake/tools/makepatch.py -m   # write the mod's patch for the launcher
```

`src/` always keeps matching the original. Changes to the game go in `mod/`.

| Folder | What is in it |
|---|---|
| `src/` | the game in C, one file for each part of the program |
| `mod/` | the changed files: mouse look, side steps, crosshair, 60 fps |
| `launcher/` | the Windows program that starts the game in Ymir |
| `tools/` | scripts to build, compare and patch |
| `build/` | lists the build needs |
| `docs/` | the notes below |

| Notes | About |
|---|---|
| [Building](docs/BUILDING.md) | setting up on Windows or Linux, making a disc image, the original compiler |
| [The mod](docs/MOD.md) | what was changed and how, and how the launcher works |
| [Matching](docs/MATCHING.md) | how to get C to compile to the original bytes |
| [Inside the project](docs/INTERNALS.md) | file names, what stays in assembly, how the functions were found |

## Don't publish the game

`QUAKE_0.BIN`, `asm/` and `quake0_codemap.txt` are derived from the copyrighted game. Keep
them out of any public repository (`.gitignore` does this for git). The same goes for disc images,
the Saturn BIOS, the emulator folder and the Saturn SDK. Have each user supply their own disc.

That means a public copy can be read, but not rebuilt as it is: the build needs `QUAKE_0.BIN` and
`asm/` (or `asm.zip`), and `tools/split.py` needs `quake0_codemap.txt` to make `asm/`.

## Credits

- **Quake** by id Software; Saturn version by Lobotomy Software, published by Sega.
- [Ghidra](https://github.com/NationalSecurityAgency/ghidra), used to take the original program apart.
- [Ymir](https://github.com/ymir-emu/Ymir), the Saturn emulator used to play and test it.
- [DOSBox Staging](https://github.com/dosbox-staging/dosbox-staging), used to run the original compiler.
- **GCC 2.7** (Cygnus build), the compiler the game was made with.

None of these people or projects are involved with or endorse this project.
