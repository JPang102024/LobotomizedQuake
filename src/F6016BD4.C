#include "ENT.H"
#include "PAD.H"
extern int D_06068168;
extern pic_t D_060815c0[];
extern void func_060169c8();

/* add a picture to the list; returns its number */
int func_06016bd4(int kind, int rect, int b, int c, int flags)
{
    int n = D_06068168++;

    D_060815c0[n].c12 = b;
    D_060815c0[n].c13 = c;
    D_060815c0[n].rect = rect;
    D_060815c0[n].f4 = 0;
    D_060815c0[n].c10 = kind;
    D_060815c0[n].s8 = -1;
    D_060815c0[n].c11 = flags;
    if (flags & 1)
        func_060169c8(&D_060815c0[n]);
    return n;
}
