#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
extern int D_06068168;
extern pic_t D_060815c0[];
extern void func_0601601c(), func_060169c8(), func_06012f80();

static __inline__ int add_pic(int kind, int rect, int b, int c, int flags)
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

/* load a picture with 16 colours of its own (kind 5) */
void func_060172f0(int f, int once)
{
    int p = func_06012f6c(0, 0x820);

    func_0601601c(f, p, 0x820);
    add_pic(5, p, 0, 0, once != 0);
    if (once)
        func_06012f80(p);
}
