#!/usr/bin/env python3
"""findfuncs.py -- find function entry points Ghidra missed in QUAKE_0.BIN.

Evidence, strongest first:
  CALL   target of "mov.l @(disp,pc),Rn ... jsr @Rn" (literal-pool call)
  BSR    target of a bsr
  PTR    4-aligned code-range pointer stored in a literal pool or data table,
         pointing at bytes that start like a function
  PRO    GCC prologue ("mov.l Rn,@-r15"* then "sts.l pr,@-r15", or "sts.l pr" alone)
         at a 4-aligned address in a non-code area, right after padding / data
A candidate is reported if it is not already a known function entry.
Output: build/candidates.txt  "addr kinds" one per line, plus a summary.
"""
import os, re, sys, collections, subprocess
P = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 0x06007000
BIN = open(os.path.join(P, 'QUAKE_0.BIN'), 'rb').read()
END = BASE + len(BIN)
w16 = lambda a: int.from_bytes(BIN[a-BASE:a-BASE+2], 'big')
w32 = lambda a: int.from_bytes(BIN[a-BASE:a-BASE+4], 'big')
def ends_block(j):
    x = w16(j)
    return x == 0x000b or x == 0x002b or (x & 0xf000) == 0xa000 or (x & 0xf0ff) == 0x402b

funcs, code = set(), set()
for l in open(os.path.join(P, 'quake0_codemap.txt')):
    p = l.split()
    if p and p[0] == 'F': funcs.add(int(p[1], 16))
    elif p and p[0] == 'I': code.add(int(p[1], 16))

def is_push(x): return (x & 0xff0f) == 0x2f06 and 8 <= ((x >> 4) & 0xf) <= 14   # mov.l Rn,@-r15 (r8..r14)
def looks_like_entry(a):
    """first instructions plausibly start a function"""
    if not (BASE <= a < END - 8) or a % 2: return False
    x = w16(a)
    if x in (0x0000, 0x0009, 0xffff): return False
    i = a
    while is_push(w16(i)) and i < a + 16: i += 2
    if w16(i) == 0x4f22: return True                       # sts.l pr,@-r15
    if i > a: return True                                  # pushes then something
    # leaf: accept if Ghidra-independent decode is a normal instruction and the
    # next 8 words contain an rts
    return any(w16(a + 2*k) == 0x000b for k in range(0, 24))

cands = collections.defaultdict(set)

# ---- CALL: pool loads feeding jsr -------------------------------------------
# decode every word in the program as an instruction (SH: fixed 16-bit)
for a in range(BASE, END - 2, 2):
    x = w16(a)
    if (x & 0xf0ff) == 0x400b:                            # jsr @Rn
        rn = (x >> 8) & 0xf
        for k in range(1, 12):                            # look back for mov.l @(d,pc),Rn
            b = a - 2*k
            if b < BASE: break
            y = w16(b)
            if (y & 0xf000) == 0xd000 and ((y >> 8) & 0xf) == rn:
                pool = ((b + 4) & ~3) + (y & 0xff) * 4
                if BASE <= pool < END:
                    t = w32(pool)
                    if BASE <= t < END and t % 2 == 0:
                        cands[t].add('CALL' if a in code else 'CALL?')
                break
            if ((y >> 8) & 0xf) == rn and (y & 0xf000) in (0xe000, 0x6000, 0x9000): break  # Rn overwritten
    elif (x & 0xf000) == 0xb000 and a in code:            # bsr
        d = x & 0xfff
        if d & 0x800: d -= 0x1000
        t = a + 4 + 2*d
        if BASE <= t < END: cands[t].add('BSR')

# ---- PTR: aligned words anywhere that point into code range ---------------------
for a in range(BASE, END - 4, 4):
    t = w32(a)
    if BASE <= t < 0x06057400 and t % 4 == 0 and a not in code and looks_like_entry(t):
        cands[t].add('PTR')

# ---- PRO: prologues in non-code areas ----------------------------------------------
for a in range(BASE, END - 8, 4):
    if a in code: continue
    x = w16(a)
    if is_push(x) or x == 0x4f22:
        prev = w16(a - 2) if a > BASE else 0
        if looks_like_entry(a) and (a - 2 not in code or prev == 0x0009 or ends_block(a - 4)):
            cands[a].add('PRO')

# ---- boundary test: what precedes a must be the end of something ----------------
pool_words = set()
for a in range(BASE, END - 2, 2):
    if a not in code: continue
    y = w16(a)
    if (y & 0xf000) == 0xd000:   # mov.l @(d,pc)
        t = ((a + 4) & ~3) + (y & 0xff) * 4; pool_words.update((t, t + 2))
    elif (y & 0xf000) == 0x9000: # mov.w @(d,pc)
        pool_words.add(a + 4 + (y & 0xff) * 2)
    elif (y & 0xff00) == 0xc700: # mova
        pool_words.add(((a + 4) & ~3) + (y & 0xff) * 4)
def boundary(a, strings=True):
    j = a - 2
    while j >= BASE:
        x = w16(j)
        if x in (0x0009, 0x0000) or j in pool_words: j -= 2; continue
        if (j - 2) % 4 == 0 and 0x06000000 <= w32(j - 2) < 0x06100000: j -= 4; continue   # pool of code not yet disassembled
        if strings and all(32 <= c < 127 or c in (0, 9, 10) for c in BIN[j-BASE:j-BASE+2]) and j not in code: j -= 2; continue  # string literal bytes
        break
    return j < BASE or ends_block(j - 2) or ends_block(j)   # j is the delay slot, or a nop delay slot was skipped as padding

DIS = {}
for l in subprocess.run(['sh4-linux-gnu-objdump', '-D', '-b', 'binary', '-m', 'sh2', '-EB', f'--adjust-vma={BASE:#x}',
                         os.path.join(P, 'QUAKE_0.BIN')], capture_output=True, text=True).stdout.splitlines():
    m = re.match(r'\s*([0-9a-f]+):\t[0-9a-f ]+\t(\S+)', l)
    if m: DIS[int(m.group(1), 16)] = m.group(2)
def not_text(a):
    head = BIN[a-BASE:a-BASE+4]
    return not all(32 <= c < 127 or c == 0 for c in head)
def strong_start(a):
    head = BIN[a-BASE:a-BASE+4]
    if all(32 <= c < 127 or c == 0 for c in head): return False                # text
    if any(DIS.get(a + 2*k, '.word') == '.word' for k in range(6)): return False  # invalid opcodes
    ws = [w16(a + 2*k) for k in range(8)]
    return any(x == 0x4f22 or is_push(x) for x in ws) or 0x000b in ws[:8]
# hand-written GCC runtime routines (lib1funcs.asm) have internal entry points
# (jump tables into shift sequences); never split them
LIB_ASM = [(0x06053bcc, 158), (0x06053c6c, 82), (0x06053cc0, 144), (0x06053d50, 138),
           (0x06053ddc, 172), (0x06053e88, 130), (0x06053f0c, 144), (0x06054f80, 34)]
in_lib_asm = lambda a: any(s < a < s + n for s, n in LIB_ASM)
# ---- LEAF: unreferenced code after a boundary: valid instructions up to an rts ---
def clean_to_rts(a):
    for k in range(0, 200):
        t = DIS.get(a + 2*k, '.word')
        if t == '.word' or (a + 2*k) in code and k > 0: return False
        if w16(a + 2*k) == 0x000b: return k >= 1
    return False
skip_to = 0
DELAYED = lambda x: x in (0x000b, 0x002b) or (x & 0xf000) in (0xa000, 0xb000) or (x & 0xf0ff) in (0x402b, 0x400b, 0x0023, 0x0003) or (x & 0xff00) in (0x8d00, 0x8f00)
is_delay_slot = lambda a: (a - 2) not in pool_words and DELAYED(w16(a - 2))
def rts_end(a):
    for k in range(0, 200):
        if w16(a + 2*k) == 0x000b: return a + 2*k + 4
    return a
looks_ptr = lambda a: (w32(a) >> 24) in (0x06, 0x26, 0x25, 0x05, 0x20, 0x22, 0x00) and w32(a) not in (0x00090009,)
for a in range(BASE, 0x06057400, 4):
    if a < skip_to or a in code or a in funcs or a in pool_words or (a + 2) in pool_words: continue
    if looks_ptr(a): continue
    if boundary(a, strings=False) and clean_to_rts(a) and w16(a) not in (0x0009, 0x0000) \
       and not is_delay_slot(a):
        cands[a].add('LEAF'); skip_to = rts_end(a)
new = {a: k for a, k in cands.items() if a not in funcs and not in_lib_asm(a)}
for a in list(new):
    k = new[a]
    if 'PRO' in k and is_push(w16(a - 2)): k.discard('PRO')           # inside a push run
    if 'LEAF' in k and (a - 2) in code and w16(a - 2) != 0x0009 and not ends_block(a - 4): k.discard('LEAF')
    if not (k & {'CALL', 'BSR'}) and not boundary(a): k.clear()        # weak evidence needs a boundary
    if k <= {'PTR', 'CALL?'} and not strong_start(a): k.clear()          # pointer-only: must look like code
    if not k: del new[a]
# a "CALL?" from undecoded bytes is only kept if it has other support
strong = {a: k for a, k in new.items() if k - {'CALL?'} or len(k) > 1}
with open(os.path.join(P, 'build', 'candidates.txt'), 'w') as f:
    for a in sorted(strong):
        f.write(f'{a:08x} {",".join(sorted(strong[a]))} {"code" if a in code else "nocode"}\n')
c = collections.Counter(','.join(sorted(k)) for k in strong.values())
print(f'known functions: {len(funcs)}; new candidates: {len(strong)}')
for k, n in c.most_common(): print(f'  {n:4d}  {k}')
print('already disassembled by Ghidra (but not a function):', sum(1 for a in strong if a in code))
