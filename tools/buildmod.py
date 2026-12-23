#!/usr/bin/env python3
"""buildmod.py  --  build the changed version of the game

  python tools/buildmod.py      build src/ with the files of mod/ in place of their namesakes
  python tools/makepatch.py -m  then write changes.patch for the launcher

src/ itself is only read, and always keeps matching the original. Everything happens in the Windows
temp folder; the result is satquake-mod/work/build/QUAKE.BIN there."""
import glob, os, re, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); TOP = os.path.dirname(ROOT)
T = os.path.join(tempfile.gettempdir(), 'satquake-mod'); P = os.path.join(T, 'project'); W = os.path.join(T, 'work')
mod = [os.path.basename(f) for f in sorted(glob.glob(os.path.join(ROOT, 'mod', '*.C')))]
if not mod: sys.exit('buildmod: there are no .C files in mod/')

shutil.rmtree(P, ignore_errors=True)
for d in ('tools', 'build'): shutil.copytree(os.path.join(ROOT, d), os.path.join(P, d))
os.makedirs(os.path.join(P, 'src'))
for f in glob.glob(os.path.join(ROOT, 'src', '*.[CH]')): shutil.copy2(f, os.path.join(P, 'src'))
for f in ('asm.zip', 'QUAKE_0.BIN', 'splitmap.txt'): shutil.copy2(os.path.join(ROOT, f), P)
for f in glob.glob(os.path.join(ROOT, 'mod', '*.[CH]')):
    if f.endswith('.C') and not os.path.exists(os.path.join(P, 'src', os.path.basename(f))): sys.exit(f'buildmod: {os.path.basename(f)} has no namesake in src/')
    shutil.copy2(f, os.path.join(P, 'src'))

env = dict(os.environ, SAT_WORK=W)              # satbuild.py looks for these next to the project
def near(var, *pat):
    h = sorted(glob.glob(os.path.join(TOP, *pat)))
    if var not in env and h: env[var] = h[-1]
near('SAT_DOSBOX', 'dosbox-staging*', 'dosbox.exe'); near('SATURN_TC', 'Sega Saturn SDKs', 'Official', 'Cygnus 2.7*')
b = os.path.join(W, 'build', 'QUAKE.BIN')
if os.path.exists(b): os.remove(b)
r = subprocess.run([sys.executable, '-B', os.path.join(P, 'tools', 'satbuild.py')], env=env, capture_output=True, text=True)
if not os.path.exists(b): sys.exit('buildmod: FAILED\n' + r.stdout + r.stderr)
new, old = open(b, 'rb').read(), open(os.path.join(ROOT, 'QUAKE_0.BIN'), 'rb').read()
if len(new) != len(old): sys.exit(f'buildmod: FAILED, {len(new)} bytes instead of {len(old)}: something moved')

# nothing outside the regions of the mod's own files may differ
span = {l.split()[0] + '.C': [int(x, 16) - 0x06007000 for x in l.split()[1:3]] for l in open(os.path.join(ROOT, 'splitmap.txt'))}
stray = [i for i in range(len(old)) if new[i] != old[i] and not any(span[m][0] <= i < span[m][1] for m in mod)]
if stray: sys.exit(f'buildmod: FAILED, {len(stray)} bytes changed outside the mod, first at {stray[0] + 0x06007000:#x}')
print(f'OK: {sum(x != y for x, y in zip(new, old))} bytes changed, all inside {", ".join(m[:-2] for m in mod)}\n  {b}')
