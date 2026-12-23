#!/usr/bin/env python3
"""read.py NAME...  --  dense pseudo-C listing of a region: literal pools inlined, saves/restores dropped,
memory as 4[r1+8] (size[address], signed), delay slots shown in {braces} after their branch."""
import sys,os,re
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..')
def op(x):
    m=re.match(r'@\((\w+),(\w+)\)$',x)
    if m: return ('[%s+%s]'%(m.group(2),m.group(1)))
    if x.startswith('@-'): return '[--%s]'%x[2:]
    if x.startswith('@') and x.endswith('+'): return '[%s++]'%x[1:-1]
    if x.startswith('@'): return '[%s]'%x[1:]
    return x.lstrip('#')
B={'and':'&=','or':'|=','xor':'^=','add':'+=','sub':'-='}
for n in sys.argv[1:]:
    L=[l.strip() for l in open(f'{R}/asm/{n}.S') if l.strip() and l[0]!='!']
    pool={};cur=[]
    lines=[l for l in L if not l.startswith(('.text','.global'))]
    for i,l in enumerate(lines):
        if re.match(r'L\w+:$',l): cur.append(l[:-1]); continue
        m=re.match(r'\.long\s+(\S+)',l)
        if m and cur: 
            for c in cur: pool[c]=re.sub(r'^_','',m.group(1)).replace('0x0000','0x').replace('func_0','f_0').replace('D_0','D_0')
        m=re.match(r'\.byte\s+0x(\w\w),0x(\w\w)',l)
        if m and cur:
            v=int(m.group(1)+m.group(2),16); v-=65536*(v>32767)
            for c in cur: pool[c]=str(v) if -1000<v<1000 else (hex(v) if v>=0 else '-'+hex(-v))
        cur=[]
    saved=set(); out=[]; prevb=False; labs={}
    txt=' '.join(lines)
    data=False
    for i,l in enumerate(lines):
        m=re.match(r'(\w+):$',l)
        if m:
            if m.group(1).startswith('_func'): out.append('\n'+m.group(1)[1:]+': ')
            elif re.search(r'\b(b[tf]|b[tf]\.s|bra|bsr)\t'+m.group(1)+r'\b','\n'.join(lines)): out.append(m.group(1)[-3:]+':')
            continue
        if l.startswith('.long'): 
            if lines[i-1][:-1] not in pool: out.append(l.replace('\t',' '))
            continue
        if l.startswith('.byte'):
            if lines[i-1][:-1] not in pool and l not in('.byte\t0x00,0x09',): out.append(l.replace('\t',' ')[:200])
            continue
        p=l.split('\t'); o=p[0]; a=re.findall(r'@\([^)]*\)|[^,]+',p[1]) if len(p)>1 else []
        if o in('mov.l','sts.l') and a[1]=='@-r15' and re.match(r'r(8|9|1\d)$|pr$',a[0]) and a[0] not in saved: s=''; saved.add(a[0])
        elif o in('mov.l','lds.l') and a[0]=='@r15+' : s=''
        elif o.startswith('mov.') and a[0] in pool: s=f'{a[1]}={pool[a[0]]}'
        elif o=='mova': s=f'r0=&{a[0]}'
        elif o.startswith('mov.'):
            z={'l':'4','w':'2','b':'1'}[o[4]]
            s=f'{a[1]}={z}{op(a[0])}' if a[0][0]=='@' else f'{z}{op(a[1])}={a[0]}'
        elif o=='mov': s=f'{a[1]}={op(a[0])}'
        elif o in B: s=f'{a[1]}{B[o]}{op(a[0])}'
        elif o.startswith(('shl','sha')): s=f'{a[0]}{"<<" if o.startswith(("shll","shal")) else ">>" if o.startswith("shar") else ">>>"}={re.sub("[^0-9]","",o) or 1}'
        elif o in('extu.w','extu.b','exts.w','exts.b'): s=f'{a[1]}={o[3:4]}{o[-1]}({a[0]})'
        elif o=='tst': s=f'T={a[0]}==0' if a[0]==a[1] else f'T=!({op(a[0])}&{a[1]})'
        elif o.startswith('cmp/'):
            c=o[4:]; s={'eq':'T=%s==%s','gt':'T=%s>%s','ge':'T=%s>=%s','hi':'T=%s>u%s','hs':'T=%s>=u%s'}.get(c,'')
            s= s%(a[1],op(a[0])) if s else f'T={a[0]}{">=0" if c=="pz" else ">0"}'
        elif o in('jsr','jmp'): s=f'{o} {a[0][1:]}'
        elif o=='nop': s='-'
        else: s=l.replace('\t',' ')
        s=re.sub(r'\bL0(\w+)\b',lambda m:m.group(1)[-3:],s)
        if prevb:
            out.append('{'+s+'}' if s not in('','-') else ''); prevb=False
        elif s!='-': out.append(s)
        if o in('jsr','jmp','bra','bsr','rts','bt.s','bf.s'): prevb=True
    s='; '.join(x for x in out if x)
    s=re.sub(r'; \{',' {',s); s=re.sub(r'(\w\w\w:);','\\1',s); s=re.sub(r'r([0-7])=(f_\w+); jsr r\1\b',lambda m:f'call{"" if m.group(1)=="0" else "V"} {m.group(2)}',s)
    s=re.sub(r'(r\d+=f_\w+); jsr (r\d+)\b',lambda m:f'jsr {m.group(1)}' if m.group(1).startswith(m.group(2)+'=') else m.group(0),s)
    s=re.sub(r':\s*; ',': ',s).replace('; ',';')
    print(f'=== {n}{s if s[0]==chr(10) else chr(10)+s}')
