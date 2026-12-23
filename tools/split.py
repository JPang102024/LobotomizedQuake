#!/usr/bin/env python3
"""split.py -- split QUAKE_0.BIN into per-function GNU-as source files for the
Cygnus 2.7-96Q3 (SOA-960904) SH toolchain, plus a linker script that rebuilds
the binary byte-for-byte.

Inputs (in the project root):
  QUAKE_0.BIN          the original executable (load address 0x06007000)
  quake0_codemap.txt   Ghidra export: "F addr size name" / "I addr len" lines
Outputs:
  asm/Fxxxxxxx.S       one file per function (address minus the leading '0')
  asm/Dxxxxxxx.S       data-only regions
  build/QUAKE.LD       linker script (object order + absolute D_ symbols)
  build/OBJLIST.TXT    object order (used by build scripts)
  splitmap.txt         segment table

Rules:
  * Every 16-bit word that Ghidra disassembled as code is emitted as a mnemonic,
    unless it is the target of a PC-relative load (then it is pool data) or the
    mnemonic does not re-encode identically (checked with modern binutils),
    in which case it is emitted as .short with the disassembly in a comment.
  * Branches and PC-relative loads inside the same file use local labels.
    Ones that cross a file boundary are emitted as raw .short (flagged XFILE).
  * Literal-pool longs that point into work RAM (0x06000000-0x060FFFFF) are
    emitted symbolically: _func_xxxxxxxx for function entries, otherwise
    _D_xxxxxxxx, which the linker script defines as an absolute address.
  * File boundaries only fall on 4-byte boundaries, because the assembler
    pads every .text section to a multiple of 4.
"""
import os, re, subprocess, sys, tempfile, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 0x06007000
RAM_LO, RAM_HI = 0x06000000, 0x06100000
BIN = open(os.path.join(ROOT, 'QUAKE_0.BIN'), 'rb').read()
END = BASE + len(BIN)
def w16(a): return int.from_bytes(BIN[a-BASE:a-BASE+2], 'big')
def w32(a): return int.from_bytes(BIN[a-BASE:a-BASE+4], 'big')

# ---- Ghidra code map ---------------------------------------------------------
funcs, code = set(), set()
for line in open(os.path.join(ROOT, 'quake0_codemap.txt')):
    p = line.split()
    if not p: continue
    if p[0] == 'F': funcs.add(int(p[1], 16))
    elif p[0] == 'I': code.add(int(p[1], 16))
funcs = {f for f in funcs if BASE <= f < END}

# ---- modern objdump: text for every word -------------------------------------
dis = {}
out = subprocess.run(['sh4-linux-gnu-objdump', '-D', '-b', 'binary', '-m', 'sh2', '-EB',
                      f'--adjust-vma={BASE:#x}', os.path.join(ROOT, 'QUAKE_0.BIN')],
                     capture_output=True, text=True, check=True).stdout
for l in out.splitlines():
    m = re.match(r'\s*([0-9a-f]+):\t[0-9a-f ]+\t(.*)$', l)
    if m: dis[int(m.group(1), 16)] = m.group(2).split('!')[0].strip().replace('\t', ' ')

# mnemonics spelled differently by the 1996 Cygnus assembler
OLD_GAS = {'muls.w': 'muls', 'mulu.w': 'mulu'}
BRANCH = {'bra', 'bsr', 'bt', 'bf', 'bt.s', 'bf.s'}
PCREL = re.compile(r'^(mov\.l|mov\.w|mova) (0x[0-9a-f]+),(r\d+)$')

# ---- pool / pc-relative targets ----------------------------------------------
pool = {}            # addr -> size (4 or 2)  (targets of mov.l / mov.w)
mova_t = set()
for a in sorted(code):
    t = dis.get(a, '')
    m = PCREL.match(t)
    if m:
        tgt = int(m.group(2), 16)
        if m.group(1) == 'mov.l': pool[tgt] = 4
        elif m.group(1) == 'mov.w': pool.setdefault(tgt, 2)
        else: mova_t.add(tgt)
pool_words = set()
for t, sz in pool.items():
    pool_words.update(range(t, t + sz, 2))
is_code = {a for a in code if a not in pool_words and BASE <= a < END}

# ---- which mnemonics re-encode identically? (check with modern gas) -----------
def plain_ok():
    texts = sorted({dis[a] for a in is_code
                    if dis.get(a) and not dis[a].startswith('.word')
                    and dis[a].split(' ')[0] not in BRANCH and not PCREL.match(dis[a])})
    with tempfile.TemporaryDirectory() as td:
        src = os.path.join(td, 't.s')
        open(src, 'w').write('\n'.join('\t' + t for t in texts) + '\n')
        r = subprocess.run(['sh4-linux-gnu-as', '--big', '--isa=sh2', '-o', td + '/t.o', src],
                           capture_output=True, text=True)
        bad_lines = set(int(x) for x in re.findall(r't\.s:(\d+): Error', r.stderr))
        if bad_lines:  # drop failing lines and retry so offsets line up
            texts2 = [t for i, t in enumerate(texts, 1) if i not in bad_lines]
            open(src, 'w').write('\n'.join('\t' + t for t in texts2) + '\n')
            subprocess.run(['sh4-linux-gnu-as', '--big', '--isa=sh2', '-o', td + '/t.o', src], check=True)
            texts = texts2
        subprocess.run(['sh4-linux-gnu-objcopy', '-O', 'binary', '-j', '.text', td + '/t.o', td + '/t.bin'], check=True)
        b = open(td + '/t.bin', 'rb').read()
    enc = {t: int.from_bytes(b[2*i:2*i+2], 'big') for i, t in enumerate(texts)}
    return enc
ENC = plain_ok()

# ---- segments -------------------------------------------------------------------
cuts = {BASE}
for f in funcs:
    if f % 4 == 0: cuts.add(f)
# split long data runs (>=64 bytes) into their own D files, but never cut away
# a pool that the preceding code still references
refs_from = collections.defaultdict(set)   # code addr -> referenced targets
for a in is_code:
    t = dis.get(a, '')
    m = PCREL.match(t)
    if m: refs_from[a].add(int(m.group(2), 16))
code_sorted = sorted(is_code)
a = BASE
data_cuts = set()
i = 0
words = list(range(BASE, END, 2))
run_start = None
for addr in words + [END]:
    if addr < END and addr not in is_code:
        if run_start is None: run_start = addr
        continue
    if run_start is not None and addr - run_start >= 64:
        # last pool word in the run referenced from code before it
        last_ref = max([t + pool.get(t, 2) for t in pool if run_start <= t < addr] + [run_start])
        s = (max(last_ref, run_start) + 3) & ~3
        if s < addr - 16:
            data_cuts.add(s)
            e = addr & ~3
            if e > s and e < END: data_cuts.add(e)   # code resumes
    run_start = None
cuts |= data_cuts
# regions that already have matched C (src/NAME.C) keep their exact boundaries:
# no new cuts inside them, and both ends stay cuts
# A C file may cover following regions too (one original source file):
#   /* MERGE: F6013E58 */  -> its region absorbs region F6013E58
# and a C file can end its region early, when data it doesn't own follows it:
#   /* ENDS: 0602dce0 */   -> region ends there; the rest becomes its own region
keep = []
old_map = os.path.join(ROOT, 'splitmap.txt')
oldreg = {}
if os.path.exists(old_map):
    for line in open(old_map):
        n, s0, e0, _ = line.split()
        oldreg[n] = (int(s0, 16), int(e0, 16))
for f in sorted(os.listdir(os.path.join(ROOT, 'src'))):
    if not f.endswith('.C'): continue
    n = f[:-2]
    if n not in oldreg: continue
    s0, e0 = oldreg[n]
    m = re.search(r'MERGE:\s*((?:F[0-9A-F]{7}\s*)+)', open(os.path.join(ROOT, 'src', f)).read())
    for mn in (m.group(1).split() if m else []):
        if mn in oldreg: e0 = max(e0, oldreg[mn][1])
    m = re.search(r'ENDS:\s*([0-9a-fA-F]{8})', open(os.path.join(ROOT, 'src', f)).read())
    if m:
        cuts.add(e0)                 # the old end still bounds the remainder
        e0 = int(m.group(1), 16)
    keep.append((s0, e0))
for s0, e0 in keep:
    cuts = {c for c in cuts if not (s0 < c < e0)}
    cuts.add(s0)
    if e0 < END: cuts.add(e0)
cuts = sorted(c for c in cuts if BASE <= c < END)
# GCC 2.7 emits a function's string literals (and other constant data it alone
# uses) in .text right before the function. Move each function's cut back over
# data that the function's own literal pool points at, so the data and the
# function end up in the same file (as in the original source file).
fstarts = sorted(c for c in cuts if c in funcs)
moved = 0
for i, c in enumerate(fstarts):
    if any(s0 < c < e0 or c == e0 for s0, e0 in keep) or c in {s0 for s0, _ in keep}: continue
    nxt = fstarts[i + 1] if i + 1 < len(fstarts) else END
    # pool longs referenced from this function's code
    tg = []
    for a in range(c, nxt, 2):
        if a in is_code:
            m = PCREL.match(dis.get(a, ''))
            if m and m.group(1) == 'mov.l':
                v = w32(int(m.group(2), 16))
                if BASE <= v < c: tg.append(v)
    if not tg: continue
    # extend back over the contiguous non-code run directly before c
    lo = c
    while lo - 2 >= BASE and (lo - 2) not in is_code and (lo - 2) not in pool_words: lo -= 2
    ref = [v for v in tg if lo <= v < c]
    if not ref: continue
    new = min(ref) & ~3
    if new < lo: new = (lo + 3) & ~3
    if new < c:
        # (new may already be a cut, e.g. the fixed end of a matched C region)
        cuts.remove(c)
        if new not in cuts: cuts.append(new)
        cuts.sort(); moved += 1
print(f'moved {moved} function boundaries back over their string/constant data')
# GCC never branches or loads PC-relative across functions, so a cut that such a
# reference crosses is in the wrong place (a second entry point inside one function,
# a shared tail, a switch case). Remove those cuts, except around kept C regions.
import bisect
fixed = {c for s0, e0 in keep for c in (s0, e0)}
refs = []
for a in is_code:
    t = dis.get(a, '')
    op = t.split(' ')[0]
    if op in BRANCH: refs.append((a, int(t.split(' ')[1], 16)))
    else:
        m = PCREL.match(t)
        if m: refs.append((a, int(m.group(2), 16)))
merged = 0
changed = True
while changed:
    changed = False
    cs = set(cuts)
    for a, t in refs:
        lo, hi = min(a, t), max(a, t)
        inside = [c for c in cuts[bisect.bisect_right(cuts, lo):bisect.bisect_right(cuts, hi)] if lo < c <= hi]
        drop = [c for c in inside if c not in fixed]
        if drop and len(drop) == len(inside):
            cs -= set(drop); merged += len(drop); changed = True
    cuts = sorted(cs)
print(f'merged {merged} cuts crossed by branches or PC-relative loads')
segs = [(cuts[i], cuts[i+1] if i + 1 < len(cuts) else END) for i in range(len(cuts))]

def fname(s, e):
    kind = 'F' if any(s <= x < e for x in is_code) else 'D'
    return kind + f'{s:08X}'[1:]   # F6007000 / D6057320

# ---- emit -----------------------------------------------------------------------
os.makedirs(os.path.join(ROOT, 'asm'), exist_ok=True)
os.makedirs(os.path.join(ROOT, 'build'), exist_ok=True)
dsyms = set()
stats = collections.Counter()
smap = []
for s, e in segs:
    name = fname(s, e)
    labels = set()
    for a in range(s, e, 2):
        if a in is_code:
            t = dis.get(a, '')
            op = t.split(' ')[0]
            if op in BRANCH:
                tgt = int(t.split(' ')[1], 16)
                if s <= tgt < e: labels.add(tgt)
            m = PCREL.match(t)
            if m:
                tgt = int(m.group(2), 16)
                if s <= tgt < e: labels.add(tgt)
    fn_here = sorted(f for f in funcs if s <= f < e)
    L = [f'! {name}.S  --  {s:#010x}..{e:#010x}  (generated by tools/split.py)',
         '\t.text']
    for f in fn_here: L.append(f'\t.global\t_func_{f:08x}')
    a = s
    while a < e:
        lab = []
        if a in funcs: lab.append(f'_func_{a:08x}:')
        if a in labels and a not in funcs: lab.append(f'L{a:08x}:')
        for x in lab: L.append(x)
        if a in is_code:
            t = dis.get(a, '')
            op = t.split(' ')[0]
            raw = w16(a)
            out_t = None
            if op in BRANCH:
                tgt = int(t.split(' ')[1], 16)
                if s <= tgt < e:
                    out_t = f'{op}\t' + (f'_func_{tgt:08x}' if tgt in funcs else f'L{tgt:08x}')
                    stats['branch'] += 1
                else:
                    out_t = f'.short\t0x{raw:04x}\t! XFILE {t}'; stats['xfile'] += 1
            elif PCREL.match(t):
                m = PCREL.match(t); tgt = int(m.group(2), 16)
                if s <= tgt < e:
                    out_t = f'{m.group(1)}\tL{tgt:08x},{m.group(3)}'; stats['pcrel'] += 1
                else:
                    out_t = f'.short\t0x{raw:04x}\t! XFILE {t}'; stats['xfile'] += 1
            elif ENC.get(t) == raw:
                out_t = t.replace(' ', '\t', 1); stats['insn'] += 1
                for new, old in OLD_GAS.items():
                    if out_t.startswith(new + '\t'): out_t = old + out_t[len(new):]
            else:
                out_t = f'.short\t0x{raw:04x}\t! {t}'; stats['rawcode'] += 1
            L.append('\t' + out_t)
            a += 2
            continue
        # data
        if a in pool and pool[a] == 4 and a % 4 == 0 and a + 4 <= e:
            v = w32(a)
            if RAM_LO <= v < RAM_HI:
                if v in funcs: L.append(f'\t.long\t_func_{v:08x}')
                else: L.append(f'\t.long\t_D_{v:08x}'); dsyms.add(v)
                stats['symlong'] += 1
            else:
                L.append(f'\t.long\t0x{v:08x}'); stats['long'] += 1
            a += 4
            continue
        # raw bytes up to the next label / code / pool long / end
        b = a; chunk = []
        while b < e and b not in is_code and not (b != a and (b in labels or b in funcs or (b in pool and pool[b] == 4 and b % 4 == 0))) and len(chunk) < 16:
            chunk.append(BIN[b - BASE]); b += 1
            if b % 2 == 0 and b in is_code: break
        L.append('\t.byte\t' + ','.join(f'0x{x:02x}' for x in chunk))
        stats['databytes'] += len(chunk)
        a = b
    open(os.path.join(ROOT, 'asm', name + '.S'), 'w', newline='\r\n').write('\n'.join(L) + '\n')
    smap.append(f'{name} {s:08x} {e:08x} {len(fn_here)}')

objs = [x.split()[0] for x in smap]
open(os.path.join(ROOT, 'splitmap.txt'), 'w').write('\n'.join(smap) + '\n')
open(os.path.join(ROOT, 'build', 'OBJLIST.TXT'), 'w').write('\n'.join(objs) + '\n')
ld = ['OUTPUT_FORMAT("coff-sh")', 'SECTIONS', '{', '  .text 0x06007000 :', '  {']
ld += [f'    OBJ/{o}.O(.text)' for o in objs]
ld += ['  }', '  .data : { *(.data) }', '  .bss : { *(.bss) *(COMMON) }', '}']
ld += [f'_D_{v:08x} = 0x{v:08x};' for v in sorted(dsyms)]
# globals that only C files name, and the libgcc helpers the compiler calls by name
csyms = set()
for f in os.listdir(os.path.join(ROOT, 'src')):
    if f.endswith(('.C', '.H')):
        csyms |= {int(x, 16) for x in re.findall(r'\bD_(06[0-9a-f]{6})\b', open(os.path.join(ROOT, 'src', f)).read())}
ld += [f'_D_{v:08x} = 0x{v:08x};' for v in sorted(csyms - dsyms)]
ld += ['%s = 0x%s;' % tuple(l.split()) for l in open(os.path.join(ROOT, 'tools', 'libsyms.txt'))]
open(os.path.join(ROOT, 'build', 'QUAKE.LD'), 'w', newline='\r\n').write('\n'.join(ld) + '\n')
print(f'{len(segs)} files ({sum(1 for o in objs if o[0]=="F")} code, {sum(1 for o in objs if o[0]=="D")} data); {len(dsyms)} D_ symbols')
print(dict(stats))
