#!/bin/sh
# register-blind diff: tools/rdiff.sh NAME [-v]
# aligns our code with the original after renaming r0-r15 and addresses, prints the changed hunks
cd "$(dirname "$0")/.." && VERBOSE=1 tools/try.sh "$1" | python3 -c '
import sys,re,difflib
A=[];B=[]
def norm(x):
    x=re.sub(r"\br\d+\b","rX",x); x=re.sub(r"0x[0-9a-f]+","A",x); return " ".join(x.split())
for l in sys.stdin:
    if "|" not in l: continue
    a,b=l[2:].split("|",1)
    p=a.split(None,1)
    if len(p)>1 and p[1].strip(): A.append(norm(p[1]))
    if b.strip(): B.append(norm(b))
sm=difflib.SequenceMatcher(None,A,B,autojunk=False)
n=0
for op,i1,i2,j1,j2 in sm.get_opcodes():
    if op=="equal": continue
    n+=max(i2-i1,j2-j1)
    if len(sys.argv)>1: print(op, A[i1:i2], "=>", B[j1:j2])
print(n,"instructions differ (registers ignored);",len(A),"vs",len(B))
' $2
