#!/usr/bin/env python3
"""makedisc.py [-o FOLDER] [-p PROGRAM] [-c GAME.cue]  --  put the rebuilt program into a copy of the disc

  python tools/satbuild.py      rebuild the program first
  python tools/makedisc.py      then make a disc image that uses it

The original disc image is only read. The copy (about 630 MB) goes to FOLDER, by default
LobotomizedQuake-disc in your user folder, which OneDrive does not sync. Running it again only
rewrites the data track, so that is quick.

-o FOLDER   where to put the new disc image
-p PROGRAM  the program to put on it (default: the QUAKE.BIN satbuild.py left in its work folder)
-c CUE      the original disc's .cue file   (default: ../Quake*/*.cue next to this project)

The program may not outgrow the space it has on the disc: 189 sectors, 387,072 bytes."""
import argparse, glob, hashlib, os, re, shutil, sys, tempfile, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TARGET_SHA1 = 'af4a997e94f03811ac060987b9fe1dbbeaeb2ff0'
SECTOR, DATA = 2352, 2048
SYNC = b'\0' + b'\xff' * 10 + b'\0'

# error detection and correction codes of a CD-ROM mode 1 sector
EDC, FWD, BACK = [], [0] * 256, [0] * 256
for i in range(256):
    e = i
    for _ in range(8): e = e >> 1 ^ (0xD8018001 if e & 1 else 0)
    EDC.append(e)
    j = i << 1 ^ (0x11D if i & 0x80 else 0)
    FWD[i] = j; BACK[i ^ j] = i

def parity(s, majors, minors, step, inc, at):
    size = majors * minors
    for major in range(majors):
        k = (major >> 1) * step + (major & 1); a = b = 0
        for _ in range(minors):
            x = s[12 + k]; k += inc
            if k >= size: k -= size
            a = FWD[a ^ x]; b ^= x
        a = BACK[FWD[a] ^ b]
        s[at + major] = a; s[at + major + majors] = a ^ b

def seal(s):
    """fill in the codes of a 2352-byte sector after its data changed"""
    e = 0
    for x in s[:2064]: e = e >> 8 ^ EDC[(e ^ x) & 255]
    s[2064:2068] = e.to_bytes(4, 'little'); s[2068:2076] = bytes(8)
    parity(s, 86, 24, 2, 86, 2076)
    parity(s, 52, 43, 86, 88, 2248)
    return s

def sector(f, n):
    f.seek(n * SECTOR); s = bytearray(f.read(SECTOR))
    if len(s) != SECTOR or s[:12] != SYNC or s[15] != 1: sys.exit(f'makedisc: sector {n} is not a mode 1 data sector')
    return s

def read(f, start, size):
    out = bytearray()
    for n in range(start, start + (size + DATA - 1) // DATA): out += sector(f, n)[16:16 + DATA]
    return bytes(out[:size])

def find_program(f):
    """(sector, offset) of the directory entry of file "0", then its first sector and size"""
    pvd = read(f, 16, DATA)
    if pvd[1:6] != b'CD001': sys.exit('makedisc: no ISO 9660 file system on track 1')
    start, size = int.from_bytes(pvd[158:162], 'little'), int.from_bytes(pvd[166:170], 'little')
    d = read(f, start, size); i = 0
    while i < size:
        n = d[i]
        if not n: i = (i // DATA + 1) * DATA; continue      # entries never cross a sector
        name = d[i + 33:i + 33 + d[i + 32]]
        if name.split(b';')[0].rstrip(b'.') == b'0':
            return start + i // DATA, i % DATA, int.from_bytes(d[i + 2:i + 6], 'little'), int.from_bytes(d[i + 10:i + 14], 'little')
        i += n
    sys.exit('makedisc: the program "0" is not on this disc')

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('-o', default=os.path.join(os.path.expanduser('~'), 'LobotomizedQuake-disc'))
ap.add_argument('-p', default=os.path.join(os.environ.get('SAT_WORK') or os.path.join(tempfile.gettempdir(), 'satquake-build'), 'build', 'QUAKE.BIN'))
ap.add_argument('-c')
a = ap.parse_args()

cues = [a.c] if a.c else sorted(glob.glob(os.path.join(glob.escape(os.path.dirname(ROOT)), 'Quake*', '*.cue')))
if not cues or not os.path.isfile(cues[0]): sys.exit('makedisc: the original .cue file was not found; give it with -c')
if len(cues) > 1: sys.exit('makedisc: more than one .cue file found; choose one with -c:\n  ' + '\n  '.join(cues))
if not os.path.isfile(a.p): sys.exit(f'makedisc: {a.p} not found; run satbuild.py first')
cue, src, out = os.path.abspath(cues[0]), os.path.dirname(os.path.abspath(cues[0])), os.path.abspath(a.o)
if os.path.normcase(os.path.realpath(out)) == os.path.normcase(os.path.realpath(src)):
    sys.exit('makedisc: the new disc needs its own folder; the original is never changed')
tracks = re.findall(r'^\s*FILE\s+"([^"]+)"', open(cue, encoding='utf-8', errors='replace').read(), re.M)
if not tracks: sys.exit('makedisc: no tracks listed in the .cue file')
for t in tracks:
    if t != os.path.basename(t) or not os.path.isfile(os.path.join(src, t)): sys.exit(f'makedisc: track not found: {t}')

prog = open(a.p, 'rb').read()
same = hashlib.sha1(prog).hexdigest() == TARGET_SHA1
print(f'program: {a.p}\n  built {time.ctime(os.path.getmtime(a.p))}, {len(prog)} bytes,',
      'identical to the original' if same else 'CHANGED from the original')
with open(os.path.join(src, tracks[0]), 'rb') as f:
    dsec, doff, first, size = find_program(f)
    if hashlib.sha1(read(f, first, size)).hexdigest() != TARGET_SHA1:
        sys.exit('makedisc: the program on this disc is not the expected one (is it an untouched Quake (USA)?)')
    room = (size + DATA - 1) // DATA
    if not prog or len(prog) > room * DATA:
        sys.exit(f'makedisc: the program is {len(prog)} bytes; the disc has room for {room * DATA}')
    new = {}
    for k in range(room):
        s = sector(f, first + k)
        if seal(bytearray(s)) != s: sys.exit(f'makedisc: sector {first + k} of the original disc is damaged')
        s[16:16 + DATA] = prog[k * DATA:(k + 1) * DATA].ljust(DATA, b'\0'); new[first + k] = seal(s)
    if len(prog) != size:                       # the directory holds the size in both byte orders
        s = sector(f, dsec); p = 16 + doff + 10
        s[p:p + 8] = len(prog).to_bytes(4, 'little') + len(prog).to_bytes(4, 'big'); new[dsec] = seal(s)

os.makedirs(out, exist_ok=True)
for t in [os.path.basename(cue)] + tracks[1:]:
    x, y = os.path.join(src, t), os.path.join(out, t)
    if not os.path.exists(y) or os.path.getsize(x) != os.path.getsize(y) or int(os.path.getmtime(x)) != int(os.path.getmtime(y)):
        shutil.copy2(x, y)
y = os.path.join(out, tracks[0])
shutil.copyfile(os.path.join(src, tracks[0]), y)
with open(y, 'r+b') as f:
    for n, s in new.items(): f.seek(n * SECTOR); f.write(s)
with open(y, 'rb') as f:                        # read it back the way the console would
    _, _, first, size = find_program(f)
    if read(f, first, size) != prog: sys.exit('makedisc: FAILED, the new disc does not hold the program')
print(f'OK: open this file in an emulator:\n  {os.path.join(out, os.path.basename(cue))}')
