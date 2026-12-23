#!/usr/bin/env python3
"""diff.py NAME  --  compare OBJ/NAME.O (from the last build) with the original bytes
of its region, e.g.  tools/diff.py F601312C
Relocated words (literal-pool addresses) are masked. Prints MATCH, or a side-by-side
disassembly (ours | original) with differing lines marked >>."""
import os, sys, re, subprocess, tempfile
P = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(P, 'tools')); from coffmatch import coff_sections
BASE = 0x06007000
name = sys.argv[1].upper().replace('.C', '').replace('.S', '')
seg = {l.split()[0]: (int(l.split()[1], 16), int(l.split()[2], 16)) for l in open(os.path.join(P, 'splitmap.txt'))}
s, e = seg[name]
data, rel = next((d, r) for n, d, r in coff_sections(open(os.path.join(P, 'OBJ', name + '.O'), 'rb').read())[1] if n == '.text')
orig = open(os.path.join(P, 'QUAKE_0.BIN'), 'rb').read()[s - BASE:e - BASE]
mask = set(j for r in rel for j in range(r, r + 4))
# the linker pads each object to a multiple of 4 with zeros
if len(data) < len(orig) and (len(data) + 3) & ~3 == len(orig) and not any(orig[len(data):]):
    data = data + bytes(len(orig) - len(data))
diff = [i for i in range(max(len(data), len(orig))) if i not in mask and (i >= len(data) or i >= len(orig) or data[i] != orig[i])]
# the literal-pool words themselves: check that each symbol is the right address
import struct
b = open(os.path.join(P, 'OBJ', name + '.O'), 'rb').read()
_, nscn, _, sp, ns, oh, _ = struct.unpack('>HHIIIHH', b[:20]); st = b[sp + 18 * ns:]
lib = dict((l.split()[0], int(l.split()[1], 16)) for l in open(os.path.join(P, 'tools', 'libsyms.txt')))
def sym(i):
    r = b[sp + 18 * i:sp + 18 * i + 18]
    n = r[:8].rstrip(b'\0').decode('latin1') if r[:4] != b'\0\0\0\0' else st[struct.unpack('>I', r[4:8])[0]:].split(b'\0')[0].decode()
    v, sec = struct.unpack('>Ih', r[8:14]); return n, v, sec
badsym = []
for k in range(nscn):
    h = b[20 + oh + 40 * k:60 + oh + 40 * k]
    if h[:5] != b'.text': continue
    relp, nrel = struct.unpack('>I', h[24:28])[0], struct.unpack('>H', h[32:34])[0]
    for q in range(nrel):
        va, si = struct.unpack('>II', b[relp + 16 * q:relp + 16 * q + 8])
        if va + 4 > len(orig) or va + 4 > len(data): continue
        n, v, sec = sym(si); w = struct.unpack('>I', data[va:va + 4])[0]; want = struct.unpack('>I', orig[va:va + 4])[0]
        if sec > 0: ok = want in (s + w, s + v + w)
        else:
            m = re.match(r'_(?:func|D)_([0-9a-f]{8})$', n)
            t = int(m.group(1), 16) if m else lib.get(n)
            ok = t is not None and (t + w) & 0xffffffff == want
        if not ok: badsym.append((va, n, w, want))
if not diff and badsym:
    print(f'SYMS   {name}: code matches, wrong pool address: ' + ', '.join(f'{s+a:08x} {n}+{w:#x} should be {x:08x}' for a, n, w, x in badsym)); sys.exit(1)
if not diff:
    print(f'MATCH  {name}  {len(data)} bytes at {s:#010x}'); sys.exit(0)
print(f'DIFF   {name}: {len(diff)} differing bytes; ours {len(data)} bytes, original {len(orig)} bytes')
def dis(b):
    with tempfile.NamedTemporaryFile(delete=False) as f: f.write(b)
    out = subprocess.run(['sh4-linux-gnu-objdump', '-D', '-b', 'binary', '-m', 'sh2', '-EB', f'--adjust-vma={s:#x}', f.name], capture_output=True, text=True).stdout
    os.unlink(f.name)
    return {int(l.split(':')[0], 16): l.split('\t', 2)[2].split('!')[0].strip() for l in out.splitlines() if ':\t' in l}
A, B = dis(data), dis(orig)
for a in range(s, s + max(len(data), len(orig)), 2):
    x, y = A.get(a, ''), B.get(a, '')
    off = a - s
    mark = '~~' if (off in mask or off + 2 in mask) else ('  ' if x == y else '>>')
    print(f'{mark} {a:08x}  {x:30s} | {y}')
sys.exit(1)
