/* register a picture for VRAM upload (func_06016bd4, inlined by the loaders) */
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
