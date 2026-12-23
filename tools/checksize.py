#!/usr/bin/env python3
"""checksize.py -- every object built from src/*.C must have a .text section exactly
as large as the address range it replaces (from splitmap.txt); otherwise the link
would shift everything after it."""
import os, sys, struct
P = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def text_size(path):
    b = open(path, 'rb').read()
    nscn, opth = struct.unpack('>H', b[2:4])[0], struct.unpack('>H', b[16:18])[0]
    for k in range(nscn):
        s = b[20 + opth + 40*k: 20 + opth + 40*k + 40]
        if s[:8].rstrip(b'\0') == b'.text':
            return struct.unpack('>I', s[16:20])[0]
    return 0

bad = 0
for line in open(os.path.join(P, 'splitmap.txt')):
    name, s, e, _ = line.split()
    if os.path.exists(os.path.join(P, 'src', name + '.C')):
        want = int(e, 16) - int(s, 16)
        got = text_size(os.path.join(P, 'OBJ', name + '.O'))
        if got != want and not ((got + 3) & ~3 == want and not any(
                open(os.path.join(P, 'QUAKE_0.BIN'), 'rb').read()[int(e, 16) - 0x06007000 - (want - got):int(e, 16) - 0x06007000])):
            print(f'SIZE MISMATCH {name}: C object is {got} bytes, region is {want} bytes '
                  f'(the C file must contain exactly the functions in {s}..{e})')
            bad += 1
sys.exit(1 if bad else 0)
