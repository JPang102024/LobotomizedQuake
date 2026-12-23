#!/usr/bin/env python3
"""permclean.py [-w] NAME...  --  after perm.py finds a match: undo every random change the match does not
need, then print what is left as a diff against the starting source (to redo by hand in src/NAME.C)."""
import sys, os, re, difflib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import perm
W = '-w' in sys.argv
for name in [x for x in sys.argv[1:] if x != '-w']:
    f = f'{perm.P}/build/perm/{name}.C'; tmp = f'/dev/shm/clean_{os.getpid()}'; os.makedirs(tmp, exist_ok=True)
    A = open(f + '.base').read().split('\n'); B = open(f).read().split('\n')[1:]; sc = perm.Score(name)
    goal = int(re.search(r'score (\d+)', open(f).read()).group(1))
    ok = lambda L: (lambda o: o is not None and sc(o) <= goal)(perm.compile_('\n'.join(L), tmp)[0])
    changed = True; cur = B
    while changed:
        changed = False
        ops = [o for o in difflib.SequenceMatcher(None, A, cur, autojunk=False).get_opcodes() if o[0] != 'equal']
        # whole hunks first, then single lines of a hunk
        for op, i1, i2, j1, j2 in reversed(ops):
            t = cur[:j1] + A[i1:i2] + cur[j2:]
            if ok(t): cur = t; changed = True; continue
            if i2 - i1 == j2 - j1:
                for k in range(i2 - i1):
                    t = list(cur); t[j1 + k] = A[i1 + k]
                    if t != cur and ok(t): cur = t; changed = True
            else:
                for k in range(j2 - 1, j1 - 1, -1):
                    t = cur[:k] + cur[k + 1:]
                    if ok(t): cur = t; changed = True
    print(f'=== {name} (score {goal})')
    print('\n'.join(l for l in list(difflib.unified_diff(A, cur, lineterm='', n=0))[2:] if l[:2] != '@@'))
    if W and goal == 0:
        import subprocess
        t = '\n'.join(cur); p = f'{perm.P}/src/{name}.C'
        if not os.path.exists(p): p = f'{perm.P}/src/nonmatching/{name}.C'
        src = open(p).read()
        fns = re.findall(r'^(\w[^\n;=]*?\b(func_0%s)\([^;{]*?\)\s*)\{' % '[0-9a-f]{7}', t, flags=re.M)
        for head, fn in fns:
            new = re.search(r'^\w[^\n;=]*\b%s\([^;{]*\)\s*\{.*?^\}' % fn, t, flags=re.M | re.S).group(0)
            old = re.search(r'^\w[^\n;=]*\b%s\([^{]*\{.*?^\}' % fn, src, flags=re.M | re.S)
            for k, v in enumerate(dict.fromkeys(re.findall(r'\bnew_var\d*\b', new)), 1): new = re.sub(r'\b%s\b' % v, 't%d' % k, new)
            new = re.sub(r'\n\s*\n', '\n', new)
            new = subprocess.run(['clang-format', '--style={BasedOnStyle: LLVM, IndentWidth: 4, BreakBeforeBraces: Linux, ColumnLimit: 110, AllowShortFunctionsOnASingleLine: None}'], input=new, capture_output=True, text=True).stdout
            src = src[:old.start()] + new.strip() + src[old.end():]
        src = re.sub(r'^/\* NONMATCHING.*?\*/\n', '', src, flags=re.S)
        open(f'{perm.P}/src/{name}.C', 'w').write(src)
        print(subprocess.run([perm.P + '/tools/try.sh', name], capture_output=True, text=True).stdout.strip())
