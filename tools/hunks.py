#!/usr/bin/env python3
"""hunks.py NAME...  --  compact aligned diff (ours -> original) of the last compile: code-shape hunks with
register names kept, or, when only registers differ, the first differing instructions."""
import sys,re,subprocess,difflib,os
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..')
for n in sys.argv[1:]:
    o=subprocess.run([sys.executable,'-I',R+'/tools/diff.py',n],capture_output=True,text=True).stdout.splitlines()
    A=[];B=[]
    for l in o[1:]:
        if '|' not in l or l.startswith('~~'): 
            if l.startswith('~~'): continue
        a,b=l[2:].split('|',1); a=a.split(None,1); a=a[1].strip() if len(a)>1 else ''; b=b.strip()
        f=lambda x:re.sub(r'\s+',' ',re.sub(r'0x60[0-9a-f]{5}','@P',x)).replace('mov.','m')
        if a: A.append(f(a))
        if b: B.append(f(b))
    N=lambda X:[re.sub(r'\br\d+\b','r',x) for x in X]
    sm=difflib.SequenceMatcher(None,N(A),N(B),autojunk=False); h=[]
    for op,i1,i2,j1,j2 in sm.get_opcodes():
        if op!='equal': h.append(f'  @{i1}/{j1}: '+'; '.join(A[i1:i2])[:400]+'   ==>   '+'; '.join(B[j1:j2])[:400])
    print(o[0] if o else n); print('\n'.join(h[:14]))
    if len(h)<4:
        r=[]
        for op,i1,i2,j1,j2 in sm.get_opcodes():
            if op=='equal':
                for k in range(i2-i1):
                    if A[i1+k]!=B[j1+k]: r.append(f'{A[i1+k]} => {B[j1+k]}')
        print('  regs:',' | '.join(r[:12]))
