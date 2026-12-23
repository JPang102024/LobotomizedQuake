#!/usr/bin/env python3
"""cmpf.py NAME [OBJ.O] [CTX] [-r|-s] [-eOFF]  --  show where our compiled code differs from the original

  python tools/satbuild.py F601A7B4        compile it first
  python tools/cmpf.py F601A7B4            then list only the parts that differ (-o ours, +orig original)

Unlike diff.py this lines the two up, so one extra instruction does not make the rest look wrong.
OBJ.O  the object to compare (default: the one satbuild.py left in its work folder)
CTX    matching lines to show before each difference (default 1)
-r     ignore which registers and stack slots are used, to see differences of structure only
-s     ignore stack slots only
-eOFF  start of the code, as a hex offset into the region, when it begins with strings or data"""
import glob, sys, re, subprocess, os, tempfile, struct, difflib
P = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); B0 = 0x06007000    # P = LobotomizedQuake/
sys.path.insert(0, os.path.join(P, 'tools')); from coffmatch import coff_sections
def objdump():
    """SH disassembler: $SAT_OBJDUMP, or joengine's next to LobotomizedQuake/ (the one satbuild.py uses)"""
    hits = [os.environ['SAT_OBJDUMP']] if os.environ.get('SAT_OBJDUMP') else sorted(glob.glob(os.path.join(
        os.path.dirname(P), 'Sega Saturn SDKs', 'Homebrew', 'joengine*', 'Compiler', 'WINDOWS', 'sh-elf', 'bin', 'objdump.exe')))
    if not hits or not os.path.exists(hits[-1]): sys.exit('SH objdump.exe not found; set SAT_OBJDUMP')
    b = os.path.dirname(hits[-1])
    os.environ['PATH'] = os.pathsep.join([b, os.path.join(b, '..', '..', 'bin'), os.environ['PATH']])
    return hits[-1]
a_ = [x for x in sys.argv[1:] if not x.startswith('-')]; norm = '-r' in sys.argv
if not a_ or '-h' in sys.argv or '--help' in sys.argv: print(__doc__); sys.exit(0)
n = a_[0].upper(); ctx = next((int(x) for x in a_[1:] if x.isdigit()), 1)
work = os.environ.get('SAT_WORK') or os.path.join(tempfile.gettempdir(), 'satquake-build')
obj = next((x for x in a_[1:] if not x.isdigit()), os.path.join(work, 'OBJ', n + '.O'))
if not os.path.exists(obj): sys.exit(f'cmpf.py: {obj} not found; run  python tools/satbuild.py {n}  first')
ent = [int(x[2:], 16) for x in sys.argv if x.startswith('-e')]
seg = {l.split()[0]: (int(l.split()[1], 16), int(l.split()[2], 16)) for l in open(os.path.join(P, 'splitmap.txt'))}
if n not in seg: sys.exit(f'cmpf.py: no region {n} in splitmap.txt')
s, e = seg[n]; orig = open(os.path.join(P, 'QUAKE_0.BIN'), 'rb').read()[s - B0:e - B0]
O = open(obj, 'rb').read()
data = bytearray(next(d for q, d, r in coff_sections(O)[1] if q == '.text'))
lib = dict((l.split()[0], int(l.split()[1], 16)) for l in open(os.path.join(P, 'tools', 'libsyms.txt')))
_, nscn, _, sp, ns, oh, _ = struct.unpack('>HHIIIHH', O[:20]); st = O[sp + 18 * ns:]
for k in range(nscn):
    h = O[20 + oh + 40 * k:60 + oh + 40 * k]
    if h[:5] != b'.text': continue
    relp, nrel = struct.unpack('>I', h[24:28])[0], struct.unpack('>H', h[32:34])[0]
    for q in range(nrel):
        va, si = struct.unpack('>II', O[relp + 16 * q:relp + 16 * q + 8]); r = O[sp + 18 * si:sp + 18 * si + 18]
        nm = r[:8].rstrip(b'\0').decode('latin1') if r[:4] != b'\0\0\0\0' else st[struct.unpack('>I', r[4:8])[0]:].split(b'\0')[0].decode()
        v, sec = struct.unpack('>Ih', r[8:14]); w = struct.unpack('>I', data[va:va + 4])[0]
        if sec > 0: w += s
        else:
            m = re.match(r'_(?:func|D)_([0-9a-f]{8})', nm); w += int(m[1], 16) if m else lib.get(nm, 0)
        data[va:va + 4] = struct.pack('>I', w & 0xffffffff)
OBJDUMP = objdump()
def full(b):
    f = tempfile.NamedTemporaryFile(delete=False); f.write(b); f.close()
    o = subprocess.run([OBJDUMP, '-D', '-b', 'binary', '-m', 'sh2', '-EB', f'--adjust-vma={s:#x}', f.name], capture_output=True, text=True).stdout
    os.unlink(f.name)
    A = {int(l.split(':')[0], 16): re.sub(r'\s+', ' ', l.split('\t', 2)[2].split('!')[0].strip()) for l in o.splitlines() if ':\t' in l}
    W = lambda a: int.from_bytes(b[a - s:a - s + 2], 'big'); L = lambda a: W(a) << 16 | W(a + 2)
    seen = set(); todo = [s + x for x in ent] or [s]
    while todo:
        a = todo.pop()
        while a in A and a not in seen:
            seen.add(a); t = A[a]; m = re.match(r'(bt|bf|bt\.s|bf\.s|bra) 0x([0-9a-f]+)', t)
            if m:
                todo.append(int(m[2], 16))
                if m[1] == 'bra': seen.add(a + 2); break
            if t.startswith('rts'): seen.add(a + 2); break
            if t.startswith('jmp'):
                seen.add(a + 2); k = a
                if '@r0' not in t:
                    m = re.match(r'mov\.l 0x([0-9a-f]+)', A[a - 2])
                    if m: todo.append(L(int(m[1], 16)))
                    break
                while k in A and not A[k].startswith('mova'): k -= 2
                if k not in A: break
                T = int(re.search(r'0x([0-9a-f]+)', A[k])[1], 16); i = 0; mn = 1 << 32
                while T + 2 * i < mn:
                    x = W(T + 2 * i); x -= 65536 * (x > 32767); todo.append(T + x)
                    if x > 0: mn = min(mn, T + x)
                    i += 1
                break
            a += 2
    R = []
    for a in sorted(seen):
        t = A[a]; m = re.match(r'mov\.([lw]) 0x([0-9a-f]+),(\w+)', t)
        if m:
            q = int(m[2], 16)
            if q - s + 4 <= len(b): t = f'mov.{m[1]} ={L(q):x},{m[3]}' if m[1] == 'l' else f'mov.w ={W(q)},{m[3]}'
        t = re.sub(r'^(b[tfr]a?(?:\.s)?|mova) 0x[0-9a-f]+', r'\1 L', t); R.append((a, t))
    return R
X, Y = full(bytes(data)), full(orig)
def key(t):
    if not norm and '-s' not in sys.argv: return t
    t = re.sub(r'@\(\d+,r15\)', '@(sp)', t); t = re.sub(r'mov\.w =(1[7-9]\d|[2-4]\d\d),', 'mov.w =sp,', t)    # large stack offsets
    t = re.sub(r'mov\.l =([0-9a-f]+),', lambda m: 'mov.l =far,' if s <= int(m[1], 16) < e else m[0], t)              # long jumps
    return re.sub(r'\br\d+\b', 'r', t) if norm else t
sm = difflib.SequenceMatcher(None, [key(t) for _, t in X], [key(t) for _, t in Y], autojunk=False)
tot = 0
for op, a, b, c, d in sm.get_opcodes():
    if op == 'equal': continue
    tot += max(b - a, d - c)
    print('---', '%05x' % (Y[min(c, len(Y) - 1)][0] & 0xfffff))
    for i in range(max(0, c - ctx), c): print('      ', Y[i][1])
    for i in range(a, b): print('  -o  ', X[i][1])
    for i in range(c, d): print('  +orig', Y[i][1])
print(f'{tot} differing lines' if tot else 'the code is the same')
