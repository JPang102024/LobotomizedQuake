# Inside the project

The target is the boot program `0` on the disc's data track, called `QUAKE_0.BIN` here (386,644 bytes,
loaded at `0x06007000`, SHA-1 `af4a997e94f03811ac060987b9fe1dbbeaeb2ff0`). It holds 1,312 functions, 733 of
them in the game's own code below `0x06040000`. The rest is Sega's library code.

The build links 1,306 source files. 726 of the 733 game functions are matched in C, which is 220,872 of
221,880 bytes (99.55%). The disc is dated 1997-11-13.

## Layout

| Path | What |
|---|---|
| `asm/Fxxxxxxx.S` | One file per function region (name = address without the leading `0`) |
| `asm/Dxxxxxxx.S` | Data-only regions (tables, strings) |
| `src/Fxxxxxxx.C` | Matched C. If `src/NAME.C` exists it replaces `asm/NAME.S` in the build |
| `build/QUAKE.LD` | Linker script: object order at `0x06007000` + absolute `D_` symbols |
| `build/OBJLIST.TXT`, `splitmap.txt` | Object order; region table (`name start end nfuncs`) |
| `quake0_codemap.txt` | Ghidra export of function entries and instruction addresses |
| `tools/ghidra/AddFuncs.java` | Ghidra script: create functions from `build/candidates.txt`, re-export the code map |
| `tools/` | Build and analysis scripts: see [Building](BUILDING.md) |
| `mod/` | Changed files for the mod: see [The mod](MOD.md) |
| `launcher/` | The Windows launcher for players |

Naming: functions are `func_xxxxxxxx`, other addresses `D_xxxxxxxx` (8 lowercase hex digits).
`D_` symbols are defined in the linker script at their original addresses.

## The comments

Every C function has a short description above it. They come from reading the code and the game's own
texts; the original names and comments are not known, so some may be wrong. `src/ENT.H` lists the message
numbers that monsters, doors and items react to. "Harm" is damage, a "step" is one of the 30 a second in
which the world moves, and a "refresh" is one of the 60 a second of the screen.

Some functions are never called. The compiler copied most of those into the functions that use them.

## What stays in assembly

Seven routines. The descriptions come from reading the assembly and what calls it; the original
names are not known.

| Routine | What it does |
|---|---|
| `F603CAA8` | works out where one 3D point lands on the screen |
| `F603CAF8` | the same for a list of points |
| `F603CB6C` | the same for a grid of points across a wall or floor, and fills in their brightness |
| `F603CC5C` | turns a list of level points to match the view, then places them on the screen |
| `F603CD68` | the same for a single point; also returns its distance |
| `F603D8AC` | unpacks compressed data while loading, probably pictures |
| `F603FFCC` | resets two values; the code after it copies a new program into memory and starts it |

The first six look hand-written (GBR divider use, branches into code after `rts`, non-GCC push
order). `F603FFCC` is partly hand-written: its first lines could be C, the program-starting code
after them could not.

`F602DFC8` also has no C file, but it is not code: its 4 bytes are the text "off", which the menu
(`F602DFCC.C`) shows.

`src/nonmatching/` is empty now. Keep the folder: `remaining.py`, `park.py` and `bulk.py`
expect it. It is not in public copies, so make it first if you use those
scripts.

## Function discovery

Ghidra's auto-analysis found 877 functions. `tools/findfuncs.py` found the rest, using
(strongest first) literal-pool `jsr` targets, `bsr` targets, code pointers in pools and
tables, GCC prologues (`mov.l rN,@-r15`... `sts.l pr,@-r15`) after a function boundary,
and leaf code that runs cleanly from a boundary to an `rts`. `AddFuncs.java` creates them
in Ghidra; repeat until `findfuncs.py` reports 0 candidates. Result: 1,312 functions.

`split.py` then:
- keeps every region that already has `src/NAME.C` exactly as it was,
- moves a function's start back over string/constant data its own pool points at,
- removes any cut that a branch or PC-relative load crosses (GCC never does that
  between functions, so those were second entry points, shared tails or switch cases).
There are no cross-file references left.

What remains undisassembled in the code area (`tools/coverage.py`): ~41 KB of tables and
numbers, ~18 KB of pointer tables and pools, ~13 KB of strings, and 84 bytes that only look
like code (a literal pool and the inside of GCC's block-copy helper). `braf` switch tables
are data; Ghidra does not always follow them, so some switch-case bodies were disassembled
by hand.

## Limitations of the asm

- Pool words pointing into work RAM are symbolic; pointers stored in data tables are
  still raw bytes. The build only matches when everything stays at its original address.
- The 1996 assembler spells `muls.w`/`mulu.w` as `muls`/`mulu`; `split.py` handles this.
- Library code (about `0x06040000` and up) is Sega SBL/GFS and the GCC runtime. It matches
  the SDK libraries and doesn't need decompiling. It could be linked from the `.A` files
  instead of assembly later.
