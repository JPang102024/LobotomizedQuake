typedef struct { short a, b, tile; char flags, c; } fr_t;
typedef struct { int n0, n1, n2; char data[1]; } hdr_t;
extern int D_060b0a18, D_060b0a00, D_060b0a24;
extern fr_t *D_060b0a30, *D_060b0a1c, *D_060b0a0c;
extern short *D_060b0a20;
extern void func_0601601c();

/* load the animation tables, rebasing picture and sound numbers */
int func_0601ceac(int f, int pic, int snd)
{
    int n, i;
    hdr_t *p;

    func_0601601c(f, &n, 4);
    p = (hdr_t *)func_06012f6c(0, n);
    func_0601601c(f, p, n);
    D_060b0a18 = p->n0;
    D_060b0a00 = p->n1;
    D_060b0a24 = p->n2;
    D_060b0a30 = (fr_t *)p->data;
    D_060b0a1c = D_060b0a30 + D_060b0a00;
    D_060b0a0c = D_060b0a1c + D_060b0a24;
    D_060b0a20 = (short *)(D_060b0a0c) + D_060b0a18;
    for (i = 0; i < D_060b0a24; i++)
        if (!(D_060b0a1c[i].flags & 128))
            D_060b0a1c[i].tile += pic;
    for (i = 0; i < D_060b0a00; i++)
        if (D_060b0a30[i].tile != -1)
            D_060b0a30[i].tile += snd;
    return 1;
}
