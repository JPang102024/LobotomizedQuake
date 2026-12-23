#!/usr/bin/env python3
"""coverage.py -- classify every byte in the code area (0x06007000..0x06057400) that
Ghidra has not disassembled, and list runs that still look like code."""
import os, re, subprocess, collections
P = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = 0x06007000; BIN = open(os.path.join(P, 'QUAKE_0.BIN'), 'rb').read()
code = set()
for l in open(os.path.join(P, 'quake0_codemap.txt')):
    p = l.split()
    if p and p[0] == 'I': code.add(int(p[1], 16))
dis = {}
for l in subprocess.run(['sh4-linux-gnu-objdump', '-D', '-b', 'binary', '-m', 'sh2', '-EB', '--adjust-vma=0x06007000',
                         os.path.join(P, 'QUAKE_0.BIN')], capture_output=True, text=True).stdout.splitlines():
    m = re.match(r'\s*([0-9a-f]+):\t[0-9a-f ]+\t(\S+)', l)
    if m: dis[int(m.group(1), 16)] = m.group(2)
runs = []; s = None
for a in range(B, 0x06057400, 2):
    if a not in code:
        if s is None: s = a
    elif s is not None: runs.append((s, a)); s = None
cls = collections.Counter(); sus = []
for s, e in runs:
    b = BIN[s-B:e-B]; n = e - s
    if n <= 8: cls['pools/padding (<=8 bytes)'] += n; continue
    if sum(32 <= c < 127 or c in (0, 9, 10) for c in b) / n > 0.9: cls['text (strings)'] += n; continue
    ws = [int.from_bytes(b[i:i+2], 'big') for i in range(0, n-1, 2)]
    valid = sum(dis.get(s+2*i, '.word') != '.word' for i in range(len(ws))) / len(ws)
    ptrs = sum(1 for i in range(0, n-3, 4) if 0x06000000 <= int.from_bytes(b[i:i+4], 'big') < 0x06100000) / (n/4)
    if ptrs > 0.4: cls['pointer tables / pools'] += n; continue
    if 0x000b in ws and valid > 0.95 and n >= 12: cls['looks like code'] += n; sus.append((s, e))
    else: cls['other data (tables, numbers)'] += n
tot = 0x06057400 - B
print(f'code area {tot} bytes, disassembled {len(code)*2} ({100*len(code)*2/tot:.1f}%)')
for k, v in cls.most_common(): print(f'  {k:30s} {v:7d} bytes')
for s, e in sus: print(f'  code-like run {s:#010x}..{e:#010x} ({e-s} bytes)')
