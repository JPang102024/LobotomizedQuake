# Building

Besides the tools below, the build needs three files made from the game, which are not in public copies:
`QUAKE_0.BIN` (the program from the disc) and `asm.zip` or `asm/`; `tools/split.py` also needs
`quake0_codemap.txt`.

## On Windows

`tools/satbuild.py` does the whole build in hidden DOSBox Staging sessions; no Linux or WSL is
needed. It needs Python 3 and two folders next to `LobotomizedQuake/`:

| Folder | What | Or set |
|---|---|---|
| `dosbox-staging*` | portable DOSBox Staging (0.83.1 used here) | `SAT_DOSBOX` = path of `dosbox.exe` |
| `Sega Saturn SDKs/Official/Cygnus 2.7*` | the compiler folder (`BIN`, `LIB`, `INCLUDE`) | `SATURN_TC` |

`-v`, `cmpf.py` and `full.py` also need an SH `objdump.exe`. They look for joengine's in
`Sega Saturn SDKs/Homebrew`, or set `SAT_OBJDUMP`.

Run these from the folder that contains `LobotomizedQuake/`:

```
python -B LobotomizedQuake/tools/satbuild.py               # full rebuild + SHA-1 check (about 60 s)
python -B LobotomizedQuake/tools/satbuild.py F601A7B4      # compile one file and compare it (no linking)
python -B LobotomizedQuake/tools/satbuild.py -v F601A7B4   # the same, side by side
python -B LobotomizedQuake/tools/cmpf.py F601A7B4          # after that: list only the parts that differ
python -B LobotomizedQuake/tools/full.py F601A7B4          # list the original code of a region
```

A good full rebuild ends with `OK: the rebuilt file matches QUAKE_0.BIN`. The work is done in a
copy in the Windows temp folder (or `SAT_WORK`), so `LobotomizedQuake/` is only read. Run one
`satbuild.py` at a time, because they share that copy. `asm/` may stay zipped as `asm.zip`.

## Playing the rebuilt game

`tools/makedisc.py` puts the rebuilt program into a separate copy of your own disc image:

```
python -B LobotomizedQuake/tools/satbuild.py     # rebuild the program first
python -B LobotomizedQuake/tools/makedisc.py     # then make the disc image
```

It reads the original from a `Quake*` folder next to `LobotomizedQuake/` (or `-c GAME.cue`) and
never changes it. The copy, about 630 MB, goes to `LobotomizedQuake-disc` in your user folder
(or `-o FOLDER`). Open its `.cue` file in a Saturn emulator. The program can be at most 387,072
bytes, which is the space it has on the disc.

After a code change `satbuild.py` says `MISMATCH`, which is expected; the program is still
built, and `makedisc.py` reports it as `CHANGED`. Code that changes size does not link yet,
because every file must keep the size of the region it replaces.

The new disc image contains the whole game: don't share it.

## On Linux

Runs on Linux (or WSL) with `dosbox` and `binutils-sh4-linux-gnu` installed, and the Cygnus
2.7 Sega Saturn toolchain folder (`BIN`, `LIB`, `INCLUDE`) at `$SATURN_TC`
(default `/home/claude/saturn`).

```
tools/build.sh        # incremental build + SHA-1 check   (~5 s for a few files)
tools/build.sh -f     # full rebuild                       (~50 s)
tools/diff.py F601312C   # compare one region with the original after a build
tools/split.py        # regenerate asm/, build/QUAKE.LD and splitmap.txt from QUAKE_0.BIN
tools/bulk.py FILE    # try many C files, or several variants of one, in a single run
tools/read.py NAME    # condensed pseudo-C listing of a region's assembly
tools/hunks.py NAME   # compact diff of the last compile (ours ==> original)
tools/remaining.py    # game regions still in assembly, with sizes
tools/park.py FILE    # move the misses listed in try.sh output to src/nonmatching/
tools/undef.py        # explain LINK FAILED: undefined or doubly defined symbols
tools/findfuncs.py    # list function entries Ghidra missed -> build/candidates.txt
tools/coverage.py     # classify the bytes Ghidra has not disassembled
```

The original DOS programs (CPP, CC1, AS, LD, OBJCOPY) run inside headless DOSBox. Each
DOSBox session runs at most 75 programs, because DOSBox runs out of internal tables after
about 100. GCC's driver (`GCC.EXE`) can't launch its stages under DOSBox, so `build.sh`
runs CPP, CC1 and AS directly. Errors from the old compiler can't be captured, so when a C
file fails, `build.sh` prints approximate diagnostics from the host's GCC instead.

### Native compiler runner (used by `try.sh`, optional but much faster)

`tools/dosrun/djrun.c` runs CPP, CC1 and AS directly on x86 Linux, without DOSBox: about 8 ms
per C file instead of 250 ms, and the old compiler's real error messages become visible. Its
output was compared with DOSBox's for all 547 C files that existed at the time and was
identical. `build.sh` still uses DOSBox, so the final check does not depend on it.

```
gcc -m32 -O2 -static -fno-stack-protector -o /usr/local/bin/djrun tools/dosrun/djrun.c
                      # needs gcc-multilib
tools/ncc.sh FILE.C OUT.O        # compile one file natively
tools/perm.py -t 120 F60218DC    # random search for a variant that matches (build/perm/)
tools/permclean.py -w F60218DC   # reduce a found match to the changes it needs, write src/
```

`perm.py` uses the AST rewriter of
[decomp-permuter](https://github.com/simonlindholm/decomp-permuter); clone it and point
`$DPERM` at it. It helps when only registers or scheduling differ. Misses with a real
difference in code shape are better solved by listing the plausible ways to write the same
code in one `bulk.py` file (`@@ NAME` starts a variant; several per name are allowed).

## The original compiler

| | |
|---|---|
| Compiler | GCC, Cygnus `2.7-96Q3`, Sega of America build `SOA-960904` (`sh-hms`, COFF) |
| Game C flags | `-m2 -O2 -fomit-frame-pointer` |
| Libraries | Sega SBL (`SEGA_SAT.A`, GFS 2.10) and GCC runtime `LIB\M2\LIBGCC.A` from the same SDK |

The flags were confirmed by matching six game functions exactly and checking that `-O2`
alone, `-O1`, `-fno-delayed-branch`, `-fno-schedule-insns2`, `-fno-strength-reduce` and
`-mhitachi` each break at least one of them. Still undecided: `-O3`, `-fschedule-insns`,
`-funroll-loops` (identical output on the functions matched so far). Individual source
files may have used different flags; check as each new file is matched.
