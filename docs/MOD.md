# The mod and the launcher

## The mod

`mod/` holds changed files. `src/` always keeps matching the original; `tools/buildmod.py` builds
it with the files of `mod/` in place of their namesakes, and checks that nothing else moved:

```
python -B LobotomizedQuake/tools/buildmod.py     # build the changed game (about 60 s)
python -B LobotomizedQuake/tools/makepatch.py -m # write changes.patch for the launcher
```

| File | Change |
|---|---|
| `F603ED88.C` | `mod_pads`: reads a mouse in either port; its buttons are fire and jump |
| `F60217BC.C` | `mod_view`: turns the view by the mouse movement; `TURN` and `LOOK` set the speed. `mod_walk`, `mod_swim`: tell it the player is in control |
| `F601E8B0.C` | `mod_keys`: while a mouse is connected, swaps left and right with the side step buttons |
| `F601F4F8.C` | `mod_cross`: a white "+" in the middle of the view; `SIZE` and `COLOUR` change it |
| `F6007588.C`, `F600BE3C.C`, `F600EE94.C` | call those instead of the original functions |
| `F600EE94.C` | also lets the game draw 60 pictures a second |

The original always waits at least one screen refresh before showing a picture, and showing it takes
another, so it never draws more than 30 pictures a second. The mod lets that wait (`lim`) drop to 0.
Player movement (60 steps a second) and the rest of the game world (30 steps) have their own fixed
rates, so the game does not run faster; monsters still move in 30 steps.

For this Ymir needs `SH2ClockFactor = 300`: at the start of the first level that gives 60 pictures a
second, 200 gives 30, and 400 adds nothing. Set the Shuttle Mouse `Sensitivity` to about 1.0: its
default of 4.0 multiplies every movement by 4, which makes the smallest turn half a degree.

New code goes in the place of functions that nothing calls (`func_0603ed88`, `func_060217bc`,
`func_0601e8b0`, `func_0601f4f8`), so every address stays the same. End such a file with `__asm__("\t.org SIZE");` to fill its region.
There are about 17 KB of such functions in the game.

## The launcher

`launcher/` holds the source of `LobotomizedQuake.exe`, which starts a player's own disc image in Ymir. Build
the player folder (`Release/LobotomizedQuake`, next to this project) with:

```
powershell -ExecutionPolicy Bypass -File LobotomizedQuake/launcher/build.ps1
python -B LobotomizedQuake/tools/makepatch.py    # add -m for the mod made by buildmod.py
```

The player adds their disc image to `data/`, and their Ymir folder with a BIOS in it. The launcher
checks that the disc is the original Quake (USA). `makepatch.py` writes only the bytes that differ
to `changes.patch`; when that file is there, the launcher makes a changed copy of the data track in
`patched/` and plays that. The player's files are never changed.

The Shuttle Mouse has no wheel, so the launcher stays open behind Ymir and turns wheel movement into
the Control Pad's Z and Y buttons (next and previous weapon). It reads their keys from `Ymir.toml`,
sends them only to Ymir's window while that is in front, and closes together with Ymir.

Share only `LobotomizedQuake.exe`, `README.txt`, `changes.patch` and an empty `data` folder.
