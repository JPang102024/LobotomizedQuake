#!/usr/bin/env python3
"""list game-code regions still in assembly: size name nfuncs  (leaf regions are marked L, parked N)"""
import os,re
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..')
done={f[:-2] for f in os.listdir(R+'/src') if f.endswith('.C')}
nm={f[:-2] for f in os.listdir(R+'/src/nonmatching') if f.endswith('.C')}
rows=[]
for l in open(R+'/splitmap.txt'):
    n,s,e,_=l.split(); s=int(s,16); e=int(e,16)
    if s>=0x6040000 or n[0]!='F' or n in done: continue
    t=open(f'{R}/asm/{n}.S').read()
    leaf=not re.search(r'\b(jsr|bsr|jmp)\b',t)
    rows.append((e-s,n,len(re.findall(r'^_func_\w+:',t,re.M)),('L' if leaf else '')+('N' if n in nm else '')))
for r in sorted(rows): print(*r)
