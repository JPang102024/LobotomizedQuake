#!/usr/bin/env python3
"""bulk.py FILE [-k]  --  split a text file of '@@ NAME' sections into src/NAME.C, compile and diff them all.
Text before the first @@ is a prelude, put at the top of every section that starts with a '%P' line.
The same NAME may appear several times: the variants are tried in order until one matches, and the
closest one is kept. '%S/old/new/' lines at the start of a section take the previous variant of that
NAME and replace text in it (use any delimiter). '%C' starts from the file now in src/ (or nonmatching)."""
import sys,os,re,subprocess
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..')
t=open(sys.argv[1]).read(); parts=re.split(r'^@@ (\w+)[ \t]*\n',t,flags=re.M)
var={}; order=[]
def cur(n):
    for p in (f'{R}/src/{n}.C',f'{R}/src/nonmatching/{n}.C'):
        if os.path.exists(p):
            s=open(p).read()
            return re.sub(r'^/\* NONMATCHING.*?\*/\n','',s,flags=re.S)
for n,b in zip(parts[1::2],parts[2::2]):
    if n not in var: var[n]=[]; order.append(n)
    if b.startswith('%P'): b=parts[0]+b.split('\n',1)[1]
    elif b.startswith('%'):
        base=cur(n) if b.startswith('%C') or not var[n] else var[n][-1][0]
        for l in b.splitlines():
            if l.startswith('%S'):
                _,o,w=l[2:].rstrip(l[2])[0:].split(l[2]) if False else l[2:].split(l[2])[0:3]
                o=o.replace('\\n','\n'); w=w.replace('\\n','\n')
                if o not in base: print('no such text in',n,':',o)
                base=base.replace(o,w)
        b=base
    var[n].append((b.strip()+'\n',None))
best={}
k=0
while True:
    todo=[n for n in order if k<len(var[n]) and best.get(n,(1,))[0]!=0]
    if not todo: break
    for n in todo: open(f'{R}/src/{n}.C','w').write(var[n][k][0])
    for i in range(0,len(todo),24):
        o=subprocess.run([R+'/tools/try.sh']+todo[i:i+24],capture_output=True,text=True).stdout
        for l in o.splitlines():
            m=re.match(r'(MATCH|DIFF|SYMS|FAILED)\s+(\w+)',l)
            if not m: print('   ',l); continue
            n=m.group(2); d=0 if m.group(1)=='MATCH' else int(re.search(r': (\d+) diff',l).group(1)) if m.group(1)=='DIFF' else 99998 if m.group(1)=='SYMS' else 99999
            if n not in best or d<best[n][0]: best[n]=(d,k,l)
            if os.environ.get('V') and len(var[n])>1: print('   ',n,'v%d'%(k+1),d)
    k+=1
for n in order: open(f'{R}/src/{n}.C','w').write(var[n][best[n][1]][0])
ok=[n for n in order if best[n][0]==0]
for n in ok:
    p=f'{R}/src/nonmatching/{n}.C'
    if os.path.exists(p): os.remove(p)
print(len(ok),'match of',len(order))
for n in order:
    if best[n][0]: print(best[n][2]+(f'  [variant {best[n][1]+1}]' if len(var[n])>1 else ''))
