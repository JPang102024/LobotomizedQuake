static __inline__ int FIXED_MUL(int a, int b)
{
    int r, h;
    __asm__ volatile ("dmuls.l %2,%3\n\tsts mach,%1\n\tsts macl,%0\n\txtrct %1,%0" : "=r" (r), "=r" (h) : "r" (a), "r" (b) : "mach", "macl");
    return r;
}
extern int D_06063e44;
extern short D_0606a068[];

/* fire colours: fade through three key colours */
void func_06021418(void)
{
    char col[3][3];
    int len[3];
    int k, i, n, f, g, r, gg, b;

    col[0][0] = 15;
    col[0][1] = 15;
    col[0][2] = 31;
    col[1][0] = 31;
    col[1][1] = 31;
    col[1][2] = 0;
    col[2][0] = 15;
    col[2][1] = 0;
    col[2][2] = 0;
    len[0] = 5;
    len[1] = 20;
    len[2] = 0;
    D_06063e44 = 1;
    n = 0;
    for (k = 0; len[k]; k++)
        for (i = 0; i < len[k]; n++, i++) {
            f = func_0604c5c4(i, len[k]);
            g = 0x10000 - f;
            r = FIXED_MUL(col[k][0], g) + FIXED_MUL(col[k + 1][0], f);
            gg = FIXED_MUL(col[k][1], g) + FIXED_MUL(col[k + 1][1], f);
            b = FIXED_MUL(col[k][2], g) + FIXED_MUL(col[k + 1][2], f);
            D_0606a068[n] = 0x8000 | (b << 10) | (gg << 5) | r;
        }
}
