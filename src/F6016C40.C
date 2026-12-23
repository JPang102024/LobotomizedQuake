typedef struct { int f0, f4; short s8; char c10; unsigned char hi : 4, lo : 4; int f12; } npic_t;
#include "ENT.H"
#include "PAD.H"
extern npic_t D_060815c0[];
extern int D_060681f0[];
extern v8_t *D_060b0a1c;
extern int D_06068160;
extern void func_060169c8();

/* get picture n ready for drawing: bring it into video memory if it is not there; returns its place */
int func_06016c40(int n)
{
    npic_t *p = &D_060815c0[n];

    if (p->hi)
        p = &D_060815c0[D_060b0a1c[D_060681f0[p->hi]].c];
    if (p->s8 == -1)
        func_060169c8(p);
    p->f4 = D_06068160;
    return p->s8;
}
