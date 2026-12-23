#!/usr/bin/env python3
"""makepatch.py [-m] [-p PROGRAM] [-o FILE]  --  write the differences between our program and the original

  python tools/satbuild.py     rebuild the program first
  python tools/makepatch.py    then write changes.patch for the launcher

-m          use the program buildmod.py made
-p PROGRAM  the changed program (default: the QUAKE.BIN satbuild.py left in its work folder)
-o FILE     the patch to write  (default: the Release folder next to this project)

The patch holds only the bytes that differ, never the original ones. Without a change there is
nothing to write, and an old patch is removed so the launcher plays the unchanged game."""
import argparse, hashlib, os, sys, tempfile, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROOM = 387072                                   # the space the program has on the disc
ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('-p', default=os.path.join(os.environ.get('SAT_WORK') or os.path.join(tempfile.gettempdir(), 'satquake-build'), 'build', 'QUAKE.BIN'))
ap.add_argument('-o', default=os.path.join(os.path.dirname(ROOT), 'Release', 'LobotomizedQuake', 'changes.patch'))
ap.add_argument('-m', action='store_true')
a = ap.parse_args()
if a.m: a.p = os.path.join(tempfile.gettempdir(), 'satquake-mod', 'work', 'build', 'QUAKE.BIN')
if not os.path.isfile(a.p): sys.exit(f'makepatch: {a.p} not found; run satbuild.py first')
old = open(os.path.join(ROOT, 'QUAKE_0.BIN'), 'rb').read(); new = open(a.p, 'rb').read()
print(f'program: {a.p}\n  built {time.ctime(os.path.getmtime(a.p))}, {len(new)} bytes')
if not new or len(new) > ROOM: sys.exit(f'makepatch: the disc has room for {ROOM} bytes')
if new == old:
    if os.path.exists(a.o): os.remove(a.o); print(f'removed the old {a.o}')
    print('No changes: the program is identical to the original, so no patch is needed.'); sys.exit(0)

runs, i, n = [], 0, len(new)
differs = lambda k: k >= len(old) or new[k] != old[k]
while i < n:
    if not differs(i): i += 1; continue
    j = i
    while j < n and differs(j) and j - i < 32: j += 1
    runs.append((i, new[i:j])); i = j
sha = lambda b: hashlib.sha1(b).hexdigest()
with open(a.o, 'w', newline='\n') as f:
    f.write(f'LobotomizedQuake patch 1\nfrom {sha(old)}\nto {sha(new)}\nsize {n}\n')
    f.writelines(f'{k:x} {b.hex()}\n' for k, b in runs)
print(f'OK: {sum(len(b) for _, b in runs)} changed bytes written to\n  {a.o}')
