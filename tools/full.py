#!/usr/bin/env python3
"""full.py NAME [ENTRY...]  --  list the original code of a region, e.g.  python tools/full.py F602DFCC

Follows branches and jump tables from ENTRY (hex addresses; default: the start of the region), so
tables and literal pools are not mistaken for code. Loaded constants are shown as =value, and * marks
a line that something jumps to. Give ENTRY when the region starts with strings or data."""
import glob, sys, re, subprocess, os, tempfile
P = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); B0 = 0x06007000    # P = LobotomizedQuake/
def objdump():
    """SH disassembler: $SAT_OBJDUMP, or joengine's next to LobotomizedQuake/ (the one satbuild.py uses)"""
    hits = [os.environ['SAT_OBJDUMP']] if os.environ.get('SAT_OBJDUMP') else sorted(glob.glob(os.path.join(
        os.path.dirname(P), 'Sega Saturn SDKs', 'Homebrew', 'joengine*', 'Compiler', 'WINDOWS', 'sh-elf', 'bin', 'objdump.exe')))
    if not hits or not os.path.exists(hits[-1]): sys.exit('SH objdump.exe not found; set SAT_OBJDUMP')
    b = os.path.dirname(hits[-1])
    os.environ['PATH'] = os.pathsep.join([b, os.path.join(b, '..', '..', 'bin'), os.environ['PATH']])
    return hits[-1]
if len(sys.argv) < 2 or sys.argv[1] in ('-h', '--help'): print(__doc__); sys.exit(0)
n = sys.argv[1].upper()
seg = {l.split()[0]: (int(l.split()[1], 16), int(l.split()[2], 16)) for l in open(os.path.join(P, 'splitmap.txt'))}
if n not in seg: sys.exit(f'full.py: no region {n} in splitmap.txt')
s, e = seg[n]; rom = open(os.path.join(P, 'QUAKE_0.BIN'), 'rb').read(); b = rom[s - B0:e - B0]
f = tempfile.NamedTemporaryFile(delete=False); f.write(b); f.close()
o = subprocess.run([objdump(), '-D', '-b', 'binary', '-m', 'sh2', '-EB', f'--adjust-vma={s:#x}', f.name], capture_output=True, text=True).stdout
os.unlink(f.name)
A = {int(l.split(':')[0], 16): re.sub(r'\s+', ' ', l.split('\t', 2)[2].split('!')[0].strip()) for l in o.splitlines() if ':\t' in l}
W = lambda a: int.from_bytes(rom[a - B0:a - B0 + 2], 'big'); L = lambda a: W(a) << 16 | W(a + 2)
seen = set(); targ = {}; tabs = []
todo = [int(x, 16) for x in sys.argv[2:]] or [s]
while todo:
    a = todo.pop()
    while a in A and a not in seen:
        seen.add(a); t = A[a]
        m = re.match(r'(bt|bf|bt\.s|bf\.s|bra|bt/s|bf/s) 0x([0-9a-f]+)', t)
        if m:
            q = int(m[2], 16); targ.setdefault(q, []).append(a); todo.append(q)
            if m[1] == 'bra': seen.add(a + 2); break
        if t.startswith('rts'): seen.add(a + 2); break
        if t.startswith('jmp'):
            seen.add(a + 2); k = a
            if '@r0' not in t:
                m = re.match(r'mov\.l 0x([0-9a-f]+)', A[a - 2])
                if m: q = L(int(m[1], 16)); targ.setdefault(q, []).append(a); todo.append(q)
                break
            while k in A and not A[k].startswith('mova'): k -= 2
            if k not in A: break
            T = int(re.search(r'0x([0-9a-f]+)', A[k])[1], 16); i = 0; mn = 1 << 32; ent = []
            while T + 2 * i < mn:
                x = W(T + 2 * i); x -= 65536 * (x > 32767); ent.append(T + x); mn = min([mn] + [y for y in ent if y > T]); i += 1
            tabs.append((T, ent)); [targ.setdefault(y, []).append(T) for y in ent]; todo += ent; break
        a += 2
for T, ent in tabs: print('TABLE %06x:' % (T & 0xffffff), ' '.join('%d:%x' % (i, y & 0xffffff) for i, y in enumerate(ent)))
for a in sorted(seen):
    t = A[a]; m = re.match(r'mov\.([lw]) 0x([0-9a-f]+),(\w+)', t)
    if m:
        q = int(m[2], 16); v = L(q) if m[1] == 'l' else W(q); v = '%x' % v if m[1] == 'l' else str(v - 65536 * (v > 32767))
        t = f'mov.{m[1]} ={v},{m[3]}'
    t = re.sub(r'\b0x0?60', '60', t)
    print(('*' if a in targ else ' ') + '%05x' % (a & 0xfffff), t)
