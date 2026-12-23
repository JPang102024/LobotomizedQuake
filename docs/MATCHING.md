# Matching notes

How to turn a function back into C that compiles to exactly the original bytes, and what the original
compiler does with different ways of writing the same thing. The names in brackets are examples in `src/`.

## The steps

1. Pick a region from `splitmap.txt` and read `asm/NAME.S` (or the function in Ghidra).
2. Write `src/NAME.C` containing **exactly** the functions in that region, in order.
   Name everything by address (`func_0604d17c`, `D_06068158`), as the asm does.
3. `tools/try.sh NAME [NAME...]` compiles and diffs without linking (natively if `djrun` is installed;
   `VERBOSE=1` shows the side-by-side). When it says `MATCH`, run `tools/build.sh` for the
   full SHA-1 check.
   `checksize.py` stops the link if the C object is not exactly the size of its region.

## First things to look for

- A call through `r0` (`mov.l ...,r0; jsr @r0`) usually means the callee returns a value
  (declare it `int`), even when the result is ignored.
- Inline `cmp/pz; bt.s; mov rX,rY; neg rX,rY` is the `abs()` builtin.
- `mul.l` means 32-bit `int` multiply; `muls`/`mulu` mean `short` operands.
- A function that takes the address of a local array keeps `r14` as a frame pointer
  even with `-fomit-frame-pointer`.
- Block order follows the C: put the "success" path inside the `if` to get it first.
- `dmuls.l / sts mach / sts macl / xtrct` is the 16.16 multiply `FIXED_MUL` in `src/FIXED.H`.
  It was a `static inline` function in the original; a macro allocates registers differently.
- A pool address that is reloaded before a store means the C stored through the global
  directly; one kept in a register (e.g. `r6`) means a local pointer to it (`T **pp = &D_x`).
- Comparison operand order matters: `s == D` and `D == s` give `cmp/eq r1,r2` vs `r2,r1`.
- Two stores of 0 with no delay-slot filling usually means `volatile` globals.
- A mask like `0xffef` (not `~16`) is loaded from the pool; `~16` becomes `mov #-17`.
- Index globally (`D_x[i].f`) when the original strength-reduces the address; use a local
  element pointer when it computes `&D_x[i]` once.
- Trailing `0x0009` padding means another function or string literals followed in the same
  source file; trailing `0x0000` is the end of an object (the linker's padding), and
  `diff.py`/`checksize.py` accept it.
- A region starts at its function's string literals when it has any: GCC 2.7 puts a
  function's strings in `.text` right before it, so they belong in the same C file.
- `MERGE: F6013E58` in a C file makes its region absorb the following region (one source
  file, two functions). `ENDS: 0602dce0` ends the region early when data it doesn't own
  follows. Both take effect when `tools/split.py` is rerun.

## Expressions, aliasing and variables

- **GCC 2.7's in-struct alias rule** decides a lot. A loop bound that is a plain global
  (`i < D_count`) is hoisted when the loop only stores into struct/array members, so write
  the global in the condition, not a local copy. A store through a plain
  `*(volatile short *)(0x05b00000 + i*32 + r)` cast (not a struct) *does* alias globals and
  forces reloads, so SCSP slot code needs that form (`SLOT_REG(n, r)` macro, or a local
  `volatile short *slot`) when the original reloads after each register write.
- `(a & X) && !(a & Y)` folds to one mask-compare; separate `if`s keep two tests.
  `x == 0 || x == 1` and `case 0: case 1:` fold to an unsigned range check (`cmp/hi`).
- Chained assignment: `D_a = D_b = 0;`. Struct copies (`*dst = *src` for a 12-byte vector)
  give the mixed `@r+`/`@(4,r)` copy sequence.
- Expression shape picks the add order: `r - (31 - i)` vs `r - 31 + i` vs `r + i - 31`.
- A short read compared after `exts.w` means `int k = field; if ((short)k != -1)`.
- A value or address computed before a global is updated, then stored afterwards, came
  from temporaries in the source (`hi = ...; lo = ...; pos += 2; h->a = hi | lo;`).
- Unsigned `switch` parameter ⇒ `cmp/hs`; a row of a 2-D array ⇒ `D[1][i]`.
- A byte read at `+3` of an `int` global is GCC narrowing `(char)D_x`.
- **Separate variables per block.** Different registers for each loop's counter or
  temporaries mean the original declared them per block (`{ int i, r, g, b; ... }`), or
  wrote a macro/`static __inline__` helper that was expanded several times
  (`F601CC48`'s `MAKE_RAMP`). Declaration order inside one block makes no difference.
- A constant address loaded from the pool (`sym+64`), with neighbours computed from it
  (`r1+68`), comes from a pointer set to a constant address (`q = &D[r][32]; *q = q[-1];`).
  `*(D[r] + i)` gives base `sym+132` plus offset `2i`; `D[r][i]` gives `sym` plus `132+2i`.
- Code that looks like flags written after every register store is a macro of the form
  `(flags |= F, reg = (reg & mask) | val)` (`F603FE4C`). A mask that disappears from the
  output is one whose cleared bits are already known to be zero, e.g. `0xffdf` vs `0xffff`.
- Two values first computed from separate statements (`x0 = a >> 16; ... cx = x0 + w/2`)
  are scheduled differently from one expression.
- `tools/rdiff.sh NAME -v` shows the differences with register names ignored, which
  separates real code-shape differences from register-allocation ones.
- Some files multiply through an `FMUL` macro that names `r11` explicitly (see
  `src/F6012D58.C`).

## Calls, prototypes and `switch`

- `diff.py` reports `SYMS` when the code matches but a pool word points at the wrong address.
  Rerun `tools/split.py` before a full build: it defines `D_` symbols that only C files name.
  If a pool word is a `D_` label in the asm, the C must use the `D_` name too.
- A call through `r1` means the callee is `void`; through `r0`, it returns a value.
- `func_0601312c` (random number) returns `unsigned short`.
- Trailing `0x0009` padding: put `MORE_FOLLOWS` (`src/PAD.H`) at the end of the C file.
- Prototype `short`/`char` parameters (`func_06034b9c`, `func_0603e5f4`): the caller then
  sign-extends each argument.
- The order of `case` bodies in the source is the order in the code. A `case` whose value is
  one below the others shows up as `add #1` before the range check.
- `<< 5` and `* 32` differ inside larger expressions (`* 32` can become `mul.l`).
- `i = call(...); e->info = i;` and `e->info = i = call(...);` store from different registers.
- A store that is not moved into a branch's delay slot, or a value reloaded right after it is
  stored, means `volatile`.
- An all-`char` struct is copied by calling `memcpy`; an `int` struct uses GCC's own
  block-copy helper (`r6` = 64 for 256 bytes, 4 for 112 bytes).
- An inline helper (`static __inline__`) often fixes register choice where the same code
  written twice does not. The shared ones are in `src/*.H` (`VDPCMD.H`, `TINT.H`, `FADE.H`,
  `READ16.H`, `ADDPIC.H`); `ENT.H`, `MKENT.H` and `SPAWN.H` hold the entity structures.

## When only a few bytes differ

- **`FIXED_MUL` is `__asm__ volatile`.** Without it, loads and constants get scheduled across the
  multiply. The same goes for the `r11` version in the spline functions (`F6012D58`, `F6012DDC`).
- **`sym+offset` addresses are hoisted out of loops more readily than plain symbols.** If the
  original keeps an address in a register across a loop and ours reloads it, the variable is
  probably a member of an array or struct that starts earlier (`D_060c3e00[1]`, not
  `D_060c3e02`: `F603D618`).
- Loop limits or addresses held in registers before the loop, and `cmp/ge` with a register,
  come from an inline helper that takes them as parameters (`fill(p, v, n)`, `copy(d, s, n)`,
  `smpc(&SF, &COMREG, 7)` in `F601D844`).
- A load and compare with no branch after it (`F601F620`, `F600AD20`) is an `if` whose body
  only set a local that is never used afterwards.
- A dead load into `r0` in the delay slots around a loop is `return n;` (`F601DAA8`).
- A call that doesn't set `r4` although `r4` holds a small constant passes that constant
  (`F6038AA0` passes 12).
- `mov.b` tested with a pool `0x00f0`, then `shlr2; and #60`, is a 4-bit field (`F6016C40`).
- A stack array placed *after* scalars whose address is taken is declared in an inner block
  (`F601739C`).
- `rts; nop` left at the very end, reached only by a few returns: the body is an inline
  function whose result the real function returns (`F602D090`).
- Checksum loop: `n--; sum = 0; for (; n + 1; n--) sum += p[n];` (`F60317D4`, `F6031868`).
- A limit computed as `n * 4` on every pass: the loop counter and the returned count are two
  variables (`F602B6CC`).
- Using one variable for two unrelated values (`F6018378`, `F602D1BC`), or two for one value,
  is often the whole difference when only registers differ.
- `x >= A && x <= B` turns into subtract-and-compare; `goto` or separate `if`s keep both
  compares (`F6034704`).
- Don't write `\&` in C files; the old preprocessor drops the file silently under DOSBox.

## Large functions

### Loops, and what is kept in registers

- `do { ... } while (0)` around a statement (as a macro would have) makes GCC count it as a
  loop. That raises the register priority of what is inside and changes what is moved out of
  loops (`F601C214`, `F60135C0`, `F60179E8`). A macro may equally need a plain `{ }` (`F60365F8`).
- A constant set once per pass (`k = 3;` near the top of the loop, used further down) is moved
  out of the loop; where it is set decides the order of the set-up code (`F6015E74`).
- Whether an address is moved out of a loop depends on the loop's size, how long the value is
  needed, and how many others were moved before it. A variable set to a constant *inside* the
  loop counts as one of those (`int first = 0;` in `F601AD7C`). `CC1 -dL` writes these decisions
  to a `.LOO` file: `moved to` or `not desirable`.
- `i * K` inside the loop and a running total give different code (`F603CE1C`, `F6009DC0`).
- Plain `while (x)` and `do ... while (x)` fill delay slots differently (`F602D7A4`).
- Struct fields let loads move out of a loop where raw-offset casts do not (`F60387EC`).

### Variables

- The same register in unrelated places is a clue that one variable was reused: `i` is the face
  counter and also the list position, and `q` is a counter, a call argument and an area
  (`F601C214`).
- One index variable set again for each corner (`k = f.v[0]; ...; k = f.v[1]; ...`) differs from
  repeating `f.v[n]` in each expression (`F601C214`).
- The reverse also happens: a separate variable in each branch, or none at all, where one shared
  variable gives the wrong registers (`F60159C8`).
- `short` locals, or a `short` with a separate `int` copy for the test (`F6018F4C`, `F601A7B4`,
  `F603CF40`).
- Statements split in two (`p[1] = i * 8; p[1] -= 100;`) or a difference halved into a variable
  before it is added (`F6009DC0`, `F601AD7C`).

### Expressions and stores

- Writing an expression out again in full, instead of keeping it in a variable, can be the whole
  difference (`list[i]->info` in `F602B9F4`, the wall number in `F601AD7C`).
- Copying a small struct in one go (`p[q] = pts[k];`) differs from copying `x` and `y`
  separately (`F601C214`).
- A store that follows an `if`/`else` may have been written in both branches; GCC merges
  identical endings (`F602D470`).
- A logical shift (`shlr16`, `shlr2`) where a signed one is expected means the variable is
  `unsigned` (`F601C214`).
- `extern unsigned char D_x` can differ from a cast at each use (`F602A970`).
- Signs of `volatile`: a `nop` left in a delay slot, a value loaded again right after it is
  stored, or a pointer loaded again on every pass. The controller variables and video memory
  writes are like this.
- Assignments to variables that live across calls can end up far from where they were written
  (`F60117B8`).
