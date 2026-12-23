#!/usr/bin/env python3
"""park.py FILE  --  FILE holds try.sh output: move every C file reported DIFF from src/ to
src/nonmatching/ (with a note of how close it is), so the build falls back to its assembly."""
import sys, re, os
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
n = 0
for l in open(sys.argv[1]):
    m = re.match(r'(DIFF|SYMS|FAILED)\s+(\w+):?\s*(.*)', l)
    if not m: continue
    name = m.group(2); src = f'{P}/src/{name}.C'
    if not os.path.exists(src): continue
    t = open(src).read()
    t = re.sub(r'^/\* NONMATCHING.*?\*/\n', '', t, flags=re.S)
    open(f'{P}/src/nonmatching/{name}.C', 'w').write(f'/* NONMATCHING {name} -- {m.group(3).strip()} */\n' + t)
    os.remove(src); n += 1
    o = f'{P}/OBJ/{name}.O'
    if os.path.exists(o): os.remove(o)
print(n, 'parked')
