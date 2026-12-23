typedef struct { int pad[11]; int ptr, f48; } item_t;
extern int D_060b0a04, D_060b0a14, D_060b0a34, D_060b0a28, D_060b0a10;
extern item_t *D_060b09f8;
extern void func_0601601c();

static __inline__ void load(int f, int *dst, int n)
{
    *dst = func_06012f6c(1, n);
    func_0601601c(f, *dst, n);
}

/* load the sprite tables */
int func_0601cf9c(int f, int base)
{
    struct { int a, b, c; } hdr;
    int n, i, *p, *q;

    func_0601601c(f, &n, 4);
    func_0601601c(f, &hdr, 12);
    D_060b0a04 = hdr.c;
    D_060b0a14 = hdr.a;
    D_060b0a34 = hdr.b;
    n = hdr.c * 52;
    D_060b09f8 = (item_t *)func_06012f6c(1, n);
    func_0601601c(f, D_060b09f8, n);
    n = D_060b0a14 * 3;
    q = &D_060b0a28;
    p = q;
    *p = func_06012f6c(1, n);
    func_0601601c(f, *p, n);
    p = &D_060b0a10;
    n = D_060b0a34 * 6;
    *p = func_06012f6c(1, n);
    func_0601601c(f, *p, n);
    for (i = 0; i < D_060b0a04; i++)
        if (D_060b09f8[i].ptr)
            D_060b09f8[i].ptr += base;
    return 1;
}
