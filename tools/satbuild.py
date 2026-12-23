#!/usr/bin/env python3
"""satbuild.py [-v] [NAME...]  --  build on Windows with DOSBox Staging (no Linux needed).

  python tools/satbuild.py                 full rebuild, link and SHA-1 check, like build.sh -f
  python tools/satbuild.py F601312C ...    compile only these and compare, like try.sh
  python tools/satbuild.py -v F60218DC     the same, with the side-by-side disassembly

A NAME that is not in src/ is looked for in src/nonmatching/.
Everything is built in a copy of the project in the Windows temp folder (or $SAT_WORK), so
this folder only ever gets read. Run one satbuild at a time: they share that copy.

Found automatically next to LobotomizedQuake/, or set these variables:
  SAT_DOSBOX  dosbox.exe                      (../dosbox-staging*/dosbox.exe)
  SATURN_TC   Cygnus 2.7 toolchain folder     (../Sega Saturn SDKs/Official/Cygnus 2.7*)
  SAT_OBJDUMP an SH objdump.exe, only for -v  (joengine's, in ../Sega Saturn SDKs/Homebrew)
"""
import filecmp, glob, hashlib, os, shutil, subprocess, sys, tempfile, time, zipfile
from concurrent.futures import ThreadPoolExecutor

SRC = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))    # LobotomizedQuake/
TOP = os.path.dirname(SRC)
W = os.environ.get('SAT_WORK') or os.path.join(tempfile.gettempdir(), 'satquake-build')
CFLAGS = os.environ.get('CFLAGS', '-m2 -O2 -fomit-frame-pointer')
TARGET_SHA1 = 'af4a997e94f03811ac060987b9fe1dbbeaeb2ff0'
NO_WINDOW = 0x08000000

def find(var, *pattern):
    hits = [os.environ[var]] if os.environ.get(var) else sorted(glob.glob(os.path.join(TOP, *pattern)))
    if not hits or not os.path.exists(hits[-1]): sys.exit(f'satbuild: {os.path.join(*pattern)} not found; set {var}')
    return os.path.abspath(hits[-1])

def mirror(sub, exts=None):
    """make W/sub hold exactly the files of LobotomizedQuake/sub (top level only)"""
    a, b = os.path.join(SRC, sub), os.path.join(W, sub); os.makedirs(b, exist_ok=True)
    want = {f for f in os.listdir(a) if os.path.isfile(os.path.join(a, f)) and (not exts or f.upper().endswith(exts))}
    for f in os.listdir(b):
        if f not in want and os.path.isfile(os.path.join(b, f)): os.remove(os.path.join(b, f))
    for f in want:
        x, y = os.path.join(a, f), os.path.join(b, f)
        if not os.path.exists(y) or not filecmp.cmp(x, y, shallow=False): shutil.copyfile(x, y)

def prepare():
    for d in ('OBJ', 'build/TMP', 'run', 'bin'): os.makedirs(os.path.join(W, d), exist_ok=True)
    mirror('src', ('.C', '.H')); mirror('tools')
    for f in ('QUAKE_0.BIN', 'splitmap.txt', 'build/QUAKE.LD', 'build/OBJLIST.TXT'):
        shutil.copyfile(os.path.join(SRC, f), os.path.join(W, f))
    if os.path.isdir(os.path.join(SRC, 'asm')): mirror('asm'); return
    z = os.path.join(SRC, 'asm.zip'); asm = os.path.join(W, 'asm')     # asm/ is kept zipped
    if os.path.isdir(asm): shutil.rmtree(asm)
    with zipfile.ZipFile(z) as f: f.extractall(W)

def dos(tag, cmds, timeout=300):
    """run DOS commands in one hidden DOSBox session: C: = toolchain, D: = working copy"""
    with open(os.path.join(W, 'build', tag + '.BAT'), 'w', newline='') as f:
        f.write('@echo off\r\n' + ''.join(c + '\r\n' for c in cmds))
    conf = os.path.join(W, 'run', tag + '.conf')
    with open(conf, 'w') as f:
        f.write(f'''[sdl]
output = texture
[dosbox]
memsize = 63
startup_verbosity = quiet
[cpu]
core = dynamic
cpu_cycles = max
cpu_cycles_protected = max
[mixer]
nosound = true
[autoexec]
mount c "{TC}"
mount d "{W}"
d:
set PATH=C:\\BIN
set GCC_EXEC_PREFIX=C:\\LIB\\
set C_INCLUDE_PATH=C:\\INCLUDE
set TMPDIR=D:\\BUILD\\TMP
CALL BUILD\\{tag}.BAT
exit
''')
    env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
    with open(os.path.join(W, 'run', tag + '.log'), 'w') as log:
        try:
            rc = subprocess.run([DOSBOX, '-noprimaryconf', '-nolocalconf', '-conf', conf], cwd=os.path.join(W, 'run'),
                                env=env, stdout=log, stderr=log, timeout=timeout, creationflags=NO_WINDOW).returncode
        except subprocess.TimeoutExpired: rc = f'stopped after {timeout} s'
    if rc: print(f'DOSBox session {tag}: {rc} (see {os.path.join(W, "run", tag + ".log")})')

def commands(o):
    if os.path.exists(f'{W}/src/{o}.C'):
        return [f'C:\\BIN\\CPP.EXE -D__sh__ -D__sh2__ -Acpu(sh) -Amachine(sh) -IC:\\INCLUDE -ISRC SRC\\{o}.C BUILD\\TMP\\{o}.I',
                f'C:\\BIN\\CC1.EXE BUILD\\TMP\\{o}.I -quiet {CFLAGS} -o BUILD\\TMP\\{o}.S',
                f'C:\\BIN\\AS.EXE BUILD\\TMP\\{o}.S -o OBJ\\{o}.O']
    return [f'C:\\BIN\\AS.EXE ASM\\{o}.S -o OBJ\\{o}.O']

def compile_all(todo):
    """returns the names that produced no object. At most 75 programs per session:
    DOSBox runs out of internal tables after about 100."""
    batches, cur = [], []
    for o in todo:
        for f in (f'{W}/OBJ/{o}.O', f'{W}/build/TMP/{o}.I', f'{W}/build/TMP/{o}.S'):
            if os.path.exists(f): os.remove(f)
        c = commands(o)
        if len(cur) + len(c) > 75: batches.append(cur); cur = []
        cur += c
    batches.append(cur)
    with ThreadPoolExecutor(max(1, min(8, (os.cpu_count() or 2) // 2))) as ex:
        list(ex.map(lambda b: dos(f'B{b[0]:02d}', b[1]), enumerate(batches)))
    return [o for o in todo if not os.path.exists(f'{W}/OBJ/{o}.O')]

def tool(*a):
    return subprocess.run([sys.executable, '-I', '-B', os.path.join(W, 'tools', a[0]), *a[1:]], capture_output=True, text=True)

args = sys.argv[1:]
if '-h' in args or '--help' in args: print(__doc__); sys.exit(0)
verbose = '-v' in args
names = [n.upper() for n in args if n != '-v']
if verbose and not names: sys.exit('satbuild: -v needs at least one NAME')
DOSBOX = find('SAT_DOSBOX', 'dosbox-staging*', 'dosbox.exe')
TC = find('SATURN_TC', 'Sega Saturn SDKs', 'Official', 'Cygnus 2.7*')
t0 = time.time()
prepare()

if names:
    for n in names:
        parked = f'{SRC}/src/nonmatching/{n}.C'
        if not os.path.exists(f'{W}/src/{n}.C'):
            if not os.path.exists(parked): sys.exit(f'satbuild: no src/{n}.C or src/nonmatching/{n}.C')
            shutil.copyfile(parked, f'{W}/src/{n}.C')
    if verbose:                      # diff.py calls the disassembler by its Linux name
        od = find('SAT_OBJDUMP', 'Sega Saturn SDKs', 'Homebrew', 'joengine*', 'Compiler', 'WINDOWS', 'sh-elf', 'bin', 'objdump.exe')
        shutil.copyfile(od, f'{W}/bin/sh4-linux-gnu-objdump.exe')
        os.environ['PATH'] = os.pathsep.join([os.path.join(W, 'bin'), os.path.join(os.path.dirname(od), '..', '..', 'bin'), os.environ['PATH']])
    bad = compile_all(names); ok = not bad
    for n in names:
        if n in bad: print(f'FAILED {n}: the compiler produced no object'); continue
        r = tool('diff.py', n); ok = ok and r.returncode == 0
        out = r.stdout.splitlines()
        if not out or (verbose and r.stderr): print(f'diff.py {n}: {r.stderr.strip()}')
        print('\n'.join(out if verbose else out[:1]))
    sys.exit(0 if ok else 1)

todo = [l.strip() for l in open(f'{W}/build/OBJLIST.TXT') if l.strip()]
print(f'objects to build: {len(todo)}', flush=True)
bad = compile_all(todo)
if bad: print(f'{len(bad)} object(s) failed; not linking: ' + ' '.join(bad[:40])); sys.exit(1)
r = tool('checksize.py')
if r.returncode: print(r.stdout + r.stderr); sys.exit(1)
for f in ('QUAKE.OUT', 'QUAKE.BIN'):
    if os.path.exists(f'{W}/build/{f}'): os.remove(f'{W}/build/{f}')
dos('LINK', ['C:\\BIN\\LD.EXE -T BUILD\\QUAKE.LD -o BUILD\\QUAKE.OUT',
             'C:\\BIN\\OBJCOPY.EXE -O binary BUILD\\QUAKE.OUT BUILD\\QUAKE.BIN'])
if not os.path.exists(f'{W}/build/QUAKE.BIN'): print('LINK FAILED (undefined symbol? check names against asm/)'); sys.exit(1)
with open(f'{W}/build/QUAKE.BIN', 'rb') as f: sha = hashlib.sha1(f.read()).hexdigest()
print(tool('progress.py').stdout, end='')
if sha == TARGET_SHA1: print(f'OK: the rebuilt file matches QUAKE_0.BIN ({sha}), {time.time() - t0:.0f} s')
else: print(f'MISMATCH: {sha} (want {TARGET_SHA1})')
sys.exit(sha != TARGET_SHA1)
