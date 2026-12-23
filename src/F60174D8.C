#include "ENT.H"
extern int D_06068164, D_06068168;
extern struct { int a, b; } D_06081430[];
extern pic_t D_060815c0[];
extern void func_0601601c(), func_06016e2c(), func_06016ef4(), func_06016fbc(), func_06017080(), func_06017164(), func_06017228(), func_060172f0();

static __inline__ int add(int kind, int rect, int b, int c, int flags)
{
    int n = D_06068168++;

    D_060815c0[n].c12 = b;
    D_060815c0[n].c13 = c;
    D_060815c0[n].rect = rect;
    D_060815c0[n].f4 = 0;
    D_060815c0[n].c10 = kind;
    D_060815c0[n].s8 = -1;
    D_060815c0[n].c11 = flags;
    return n;
}

/* load the pictures of a level: each starts with its format number */
int func_060174d8(int f)
{
    int n, i, t;
    short kind;

    func_0601601c(f, &n, 4);
    for (i = 0; i < n; i++) {
        func_0601601c(f, &kind, 2);
        t = kind;
        switch (t) {
        case 50:
            func_06016e2c(f, 0);
            break;
        case 1:
            func_0601601c(f, &D_06081430[D_06068164], 8);
            add(2, (int)&D_06081430[D_06068164], 0, 0, 0);
            D_06068164++;
            break;
        case 106:
            func_06016fbc(f, 0);
            break;
        case 108:
            func_06017164(f, 0);
            break;
        case 52:
            func_06016ef4(f, 0);
            break;
        case 114:
            func_06017228(f, 0);
            break;
        case 130:
        case 0x482:
            func_060172f0(f, kind & 0x400);
            break;
        case 0x22a:
        case 0x22c:
            func_06017080(f, t);
            break;
        }
    }
    return n;
}
