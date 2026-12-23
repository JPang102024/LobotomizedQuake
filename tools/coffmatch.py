import sys, struct, re
def ar_members(p):
    d=open(p,'rb').read(); assert d[:8]==b'!<arch>\n', d[:8]
    i=8; out=[]; strtab=b''
    while i+60<=len(d):
        h=d[i:i+60]; name=h[:16].decode('latin1').strip(); size=int(h[48:58])
        body=d[i+60:i+60+size]
        if name=='//': strtab=body
        elif name not in ('/',''):
            if name.startswith('/') and name[1:].isdigit():
                o=int(name[1:]); name=strtab[o:strtab.index(b'/',o)].decode()
            out.append((name.rstrip('/'),body))
        i+=60+size+(size&1)
    return out
def coff_sections(b):
    magic,nscn,_,symptr,nsyms,opth,flags=struct.unpack('>HHIIIHH',b[:20])
    secs=[]; o=20+opth
    for k in range(nscn):
        s=b[o+40*k:o+40*k+40]
        nm=s[:8].rstrip(b'\0').decode('latin1')
        _,_,size,scn,rel,_,nrel,_,fl=struct.unpack('>IIIIIIHHI',s[8:])
        data=b[scn:scn+size] if scn else b''
        relocs=[struct.unpack('>I',b[rel+16*r:rel+16*r+4])[0] for r in range(nrel)]
        secs.append((nm,data,relocs))
    return magic,secs
def masked_regex(data,relocs):
    m=bytearray(len(data))
    for r in relocs:
        for j in range(4):
            if 0<=r+j<len(data): m[r+j]=1
    return re.compile(b''.join(b'.' if m[j] else re.escape(data[j:j+1]) for j in range(len(data))),re.S)
if __name__=='__main__':
    target=open(sys.argv[1],'rb').read(); B=0x06007000
    tot=found=0
    for lib in sys.argv[2:]:
        print('=====',lib.split('/')[-2:] )
        for name,body in ar_members(lib):
            try: magic,secs=coff_sections(body)
            except Exception as e: print('  ?',name,e); continue
            for nm,data,rel in secs:
                if nm!='.text' or len(data)<8: continue
                tot+=1
                hits=[B+m.start() for m in masked_regex(data,rel).finditer(target)]
                if hits: found+=1
                print(f'  {"MATCH" if hits else "  -  "} {name:16s} text={len(data):5d} relocs={len(rel):3d} {[hex(h) for h in hits[:3]]}')
    print('matched',found,'of',tot)
