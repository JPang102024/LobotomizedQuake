#!/usr/bin/env python3
"""perm.py [-c] [-t SECONDS] [-j JOBS] NAME...  --  random search for a C variant that matches.
Starts from src/NAME.C (or src/nonmatching/NAME.C), rewrites it at random (temporaries, statement and
operand order, casts, types...), compiles each variant with the original CC1 and AS under djrun and keeps
the closest. -c continues from the best variant of earlier runs. Best variants go to build/perm/NAME.C; it never touches src/. Uses the AST rewriter from
https://github.com/simonlindholm/decomp-permuter, cloned at $DPERM (default /home/claude/dperm)."""
import sys, os, re, struct, subprocess, random, time, difflib, tomllib, multiprocessing as mp, shutil
P = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
S = os.environ.get('SATURN_TC', '/home/claude/saturn')
sys.path.insert(0, os.environ.get('DPERM', '/home/claude/dperm'))
BASE = 0x06007000
BIN = open(P + '/QUAKE_0.BIN', 'rb').read()
SEG = {l.split()[0]: (int(l.split()[1], 16), int(l.split()[2], 16)) for l in open(P + '/splitmap.txt')}
LIB = dict((l.split()[0], int(l.split()[1], 16)) for l in open(P + '/tools/libsyms.txt'))
FLAGS = ['-quiet', '-m2', '-O2', '-fomit-frame-pointer', '-w']

def link(b, s):
    """object bytes -> (text placed at s with symbols filled in)"""
    _, nscn, _, sp, ns, oh, _ = struct.unpack('>HHIIIHH', b[:20]); st = b[sp + 18 * ns:]
    h = b[20 + oh:60 + oh]; sz, ptr, relp = struct.unpack('>III', h[16:28]); nrel = struct.unpack('>H', h[32:34])[0]
    t = bytearray(b[ptr:ptr + sz])
    for q in range(nrel):
        va, si = struct.unpack('>II', b[relp + 16 * q:relp + 16 * q + 8])
        r = b[sp + 18 * si:sp + 18 * si + 18]; v, sec = struct.unpack('>Ih', r[8:14])
        n = r[:8].rstrip(b'\0').decode('latin1') if r[:4] != b'\0\0\0\0' else st[struct.unpack('>I', r[4:8])[0]:].split(b'\0')[0].decode()
        if sec > 0: a = s
        else:
            m = re.match(r'_(?:func|D)_([0-9a-f]{8})$', n); a = int(m.group(1), 16) if m else LIB.get(n, 0xdead0000)
        w = struct.unpack('>I', t[va:va + 4])[0]; t[va:va + 4] = struct.pack('>I', (a + w) & 0xffffffff)
    return bytes(t)

def lines(t):
    """halfwords -> [(shape, full)]; shape has no register numbers; pool loads show their value"""
    n = len(t) // 2; H = struct.unpack(f'>{n}H', t[:n * 2]); data = set(); out = []
    for i, w in enumerate(H):
        if i in data: continue
        k = w >> 12
        if k == 13 or k == 9:
            if k == 13: j = ((i * 2 & ~3) + 4 + (w & 255) * 4) // 2; v = (H[j], H[j + 1]) if j + 1 < n else 0; data |= {j, j + 1}
            else: j = i + 2 + (w & 255); v = H[j] if j < n else 0; data.add(j)
            out.append(((k, v), (k, v, w >> 8 & 15)))
        elif k == 12 and (w >> 8) == 0xc7: out.append(((k, 7), (k, 7)))
        elif k in (10, 11) or (w >> 8) in (0x89, 0x8b, 0x8d, 0x8f):
            out.append((w >> 8 if k == 8 else k,) * 2)
        elif k in (0, 2, 3, 4, 6): 
            if k == 0 and (w & 15) < 4 or k == 0 and (w & 15) in (9, 10, 11) or k == 4: out.append((w & 0xf0ff, w))
            else: out.append((w & 0xf00f, w))
        elif k in (1, 5): out.append((w & 0xf00f, w))
        elif k in (7, 14): out.append((w & 0xf0ff, w))
        elif k == 8: out.append((w & 0xff0f if (w >> 8) in (0x80, 0x81, 0x84, 0x85) else w, w))
        else: out.append((w, w))
    return out

class Score:
    def __init__(self, name):
        self.s, e = SEG[name]; self.t = BIN[self.s - BASE:e - BASE]
        self.B = lines(self.t); self.sm = difflib.SequenceMatcher(None, autojunk=False); self.sm.set_seq2([a for a, _ in self.B])
    def __call__(self, obj):
        t = link(obj, self.s)
        if t == self.t or (len(t) < len(self.t) and (len(t) + 3) & ~3 == len(self.t) and t + bytes(len(self.t) - len(t)) == self.t): return 0
        A = lines(t); self.sm.set_seq1([a for a, _ in A]); c = 1; dele = []; ins = []
        for op, i1, i2, j1, j2 in self.sm.get_opcodes():
            if op == 'equal':
                for i, j in zip(range(i1, i2), range(j1, j2)):
                    if A[i][1] != self.B[j][1]: c += 5
            else:
                dele += [A[i][0] for i in range(i1, i2)]; ins += [self.B[j][0] for j in range(j1, j2)]
        ins2 = list(ins); mv = 0
        for d in dele:
            if d in ins2: ins2.remove(d); mv += 1
        return c + 60 * mv + 100 * (len(dele) - mv + len(ins2))

class Src:
    """preprocess NAME.C and hide what pycparser cannot read"""
    def __init__(self, name, path, tmp):
        for a, b in (('I', S + '/INCLUDE'), ('S', P + '/src')):
            if not os.path.lexists(f'{tmp}/{a}'): os.symlink(b, f'{tmp}/{a}')
        shutil.copy(path, tmp + '/x.C')
        r = subprocess.run(['djrun', S + '/BIN/CPP.EXE', '-P', '-II', '-IS', 'x.C', 'x.i'], cwd=tmp, capture_output=True, text=True)
        t = open(tmp + '/x.i').read(); t = re.sub(r'^#.*\n', '', t, flags=re.M); self.tail = ''; self.hidden = []
        for m in re.findall(r'^__asm__\([^\n]*\);\s*$', t, flags=re.M): t = t.replace(m, ''); self.tail += m + '\n'
        t = t.replace('__inline__', 'inline')
        fns = re.findall(r'^((?:static )?(?:inline )?[^\n;={}]*?\b(\w+)\(([^)]*)\)[^\n;]*\n?(?:[^\n{}]*;\n)*)\{\n(.*?)^\}\n', t, flags=re.M | re.S)
        self.inl = []; self.fns = []
        for head, fn, args, body in fns:
            if '__asm__' in body:
                full = head + '{\n' + body + '}\n'; t = t.replace(full, head.strip() + ';\n'); self.hidden.append((fn, full))
            elif 'inline' in head: self.inl.append(fn)
            else: self.fns.append(fn)
        used = set(re.findall(r'\b(func_[0-9a-f]{8})\s*\(', t)); decl = set()
        for m in re.findall(r'^(?:extern|static|int|void|short|char|unsigned)[^\n{]*', t, flags=re.M): decl |= set(re.findall(r'\b(func_[0-9a-f]{8})\s*\(', m))
        hd = ''.join(f'extern int {f}();\n' for f in sorted(used - decl - {f[1] for f in fns}))
        for f in ('abs',):
            if re.search(r'\b%s\(' % f, t) and not re.search(r'extern int %s' % f, t) and f not in self.inl: hd += f'extern int {f}(int);\n'
        self.base = hd + t
    def full(self, c):
        for fn, text in self.hidden: c = re.sub(r'^[^\n]*\b%s\([^\n]*\);$' % fn, lambda m: text, c, count=1, flags=re.M)
        return c + '\n' + self.tail

def compile_(c, tmp):
    open(tmp + '/y.i', 'w').write(c)
    for f in ('y.s', 'y.o'):
        if os.path.exists(f'{tmp}/{f}'): os.unlink(f'{tmp}/{f}')
    r = subprocess.run(['djrun', S + '/BIN/CC1.EXE', 'y.i'] + FLAGS + ['-o', 'y.s'], cwd=tmp, capture_output=True)
    if r.returncode or not os.path.exists(tmp + '/y.s'): return None, r.stderr.decode('latin1')
    r = subprocess.run(['djrun', S + '/BIN/AS.EXE', 'y.s', '-o', 'y.o'], cwd=tmp, capture_output=True)
    return (open(tmp + '/y.o', 'rb').read() if os.path.exists(tmp + '/y.o') else None), r.stderr.decode('latin1')

W = tomllib.load(open(os.environ.get('DPERM', '/home/claude/dperm') + '/default_weights.toml', 'rb'))
W = {**W['base'], **W['gcc'], 'perm_remove_ast': 1, 'perm_reorder_stmts': 25, 'perm_commutative': 15, 'perm_struct_ref': 0, 'perm_pad_var_decl': 0}

CONT = '-c' in sys.argv

def work(a):
    name, seed, secs = a
    from src.candidate import Candidate
    from src.perm.perm import EvalState
    tmp = f'/dev/shm/perm_{name}_{seed}_{os.getpid()}'; os.makedirs(tmp, exist_ok=True)
    try:
        path = f'{P}/src/{name}.C'
        if not os.path.exists(path): path = f'{P}/src/nonmatching/{name}.C'
        src = Src(name, path, tmp); sc = Score(name); old = f'{P}/build/perm/{name}.C'
        if CONT and os.path.exists(old):
            o, _ = compile_(src.full(src.base), tmp)
            if not o or sc(o) >= int(re.search(r'score (\d+)', open(old).read()).group(1)): src = Src(name, old, tmp)
        rng = random.Random(seed)
        o, err = compile_(src.full(src.base), tmp)
        if not o: return name, None, None, 'base does not compile: ' + err[:300], 0
        fl = src.fns * 3 + src.inl
        try: c = Candidate.from_source(src.base, EvalState(), src.fns[-1], W, 1); o2, err = compile_(src.full(c.get_source()), tmp)
        except Exception as x: return name, None, None, f'parse: {type(x).__name__} {str(x)[:200]}', 0
        if not o2: return name, None, None, 'printed source does not compile: ' + err[:300], 0
        first = sc(o); s0 = sc(o2); best = s0; pool = [(s0, c.get_source())]; seen = set(); n = 0; t0 = time.time()
        while time.time() - t0 < secs and best:
            n += 1
            sco, b = pool[0] if rng.random() < .5 else rng.choice(pool)
            try:
                c = Candidate.from_source(b, EvalState(), rng.choice(fl), W, rng.randrange(1 << 30))
                for _ in range(rng.choice((1, 1, 2, 3))): c.randomize_ast()
                t = c.get_source()
            except Exception: continue
            if hash(t) in seen: continue
            seen.add(hash(t)); o, _ = compile_(src.full(t), tmp)
            if not o: continue
            v = sc(o)
            if v < best: best = v; pool = [(v, t)] + [p for p in pool if p[0] <= v + 60][:12]
            elif v <= best + 10 and len(t) < len(b) * 1.5: pool = [pool[0]] + ([(v, t)] + pool[1:])[:12]
        if best < s0 or best == 0:
            os.makedirs(P + '/build/perm', exist_ok=True); f = f'{P}/build/perm/{name}.C'
            if not os.path.exists(f) or int(re.search(r'score (\d+)', open(f).read()).group(1)) > best:
                open(f, 'w').write(f'/* score {best} */\n' + src.full(pool[0][1]))
                if not os.path.exists(f + '.base'): open(f + '.base', 'w').write(src.full(Candidate.from_source(src.base, EvalState(), src.fns[-1], W, 1).get_source()))
        return name, first, best, '', n
    except Exception as x: return name, None, None, f'{type(x).__name__}: {x}', 0
    finally: shutil.rmtree(tmp, ignore_errors=True)

if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if x != '-c']; secs = 60; jobs = os.cpu_count()
    while a and a[0][:2] in ('-t', '-j'):
        if a[0] == '-t': secs = float(a[1])
        else: jobs = int(a[1])
        a = a[2:]
    seed = random.randrange(1 << 20)
    with mp.Pool(jobs) as pool:
        for r in pool.imap_unordered(work, [(n, seed, secs) for n in a]):
            print(f'{r[0]}: start {r[1]} best {r[2]} after {r[4]} tries {r[3]}' + ('   *** MATCH' if r[2] == 0 else ''), flush=True)
