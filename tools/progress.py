#!/usr/bin/env python3
"""progress.py -- how much of the game's own code is decompiled (built from src/*.C).
Library code (Sega SBL/GFS, GCC runtime) at 0x06040000 and above is not counted."""
import os
P = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAME_END = 0x06040000
tot = done = nf = nd = 0
for line in open(os.path.join(P, 'splitmap.txt')):
    name, s, e, nfun = line.split(); s, e = int(s, 16), int(e, 16)
    if name[0] != 'F' or s >= GAME_END: continue
    size = min(e, GAME_END) - s
    tot += size; nf += int(nfun)
    if os.path.exists(os.path.join(P, 'src', name + '.C')):
        done += size; nd += int(nfun)
print(f'game code in C: {done}/{tot} bytes ({100*done/tot:.2f}%), {nd}/{nf} functions')
