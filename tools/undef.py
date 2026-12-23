#!/usr/bin/env python3
"""undef.py -- list symbols that objects in build/OBJLIST.TXT need but nothing defines, and
symbols defined twice (use when tools/build.sh says LINK FAILED)."""
import os, struct, re
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
defd = {}; need = {}
for l in open(P + '/build/QUAKE.LD'):
    m = re.match(r'(\w+) = 0x', l)
    if m: defd.setdefault(m.group(1), []).append('QUAKE.LD')
for o in open(P + '/build/OBJLIST.TXT').read().split():
    d = open(f'{P}/OBJ/{o}.O', 'rb').read()
    sp, n = struct.unpack('>II', d[8:16]); st = sp + n * 18; i = 0
    while i < n:
        e = d[sp + i*18:sp + i*18 + 18]
        nm = d[st + struct.unpack('>I', e[4:8])[0]:].split(b'\0')[0] if e[:4] == b'\0\0\0\0' else e[:8].rstrip(b'\0')
        val, sec, typ, cls, aux = struct.unpack('>IhHBB', e[8:18])
        nm = nm.decode('latin1')
        if cls == 2:
            if sec: defd.setdefault(nm, []).append(o)
            elif val: print('common', nm, o)
            else: need.setdefault(nm, []).append(o)
        i += 1 + aux
for s in sorted(need):
    if s not in defd: print('undefined', s, need[s][:6])
for s in sorted(defd):
    if len(defd[s]) > 1: print('twice', s, defd[s])
