extern short D_060c3e02;
extern int D_060c7020[];
extern void func_06034b9c(int, short, short, short, short *, short *);

/* the same, shaded from colour a (top) to b (bottom) */
void func_0603d6ac(int x, int y, unsigned char *s, int adv, unsigned short a, unsigned short b, int flags)
{
    short p[2];
    short col[4];

    col[0] = a;
    col[1] = a;
    col[2] = b;
    col[3] = b;
    p[0] = x;
    p[1] = y;
    while (*s) {
        func_06034b9c(0, flags | 0x8c, D_060c7020[*s - 48], D_060c3e02 + *s - 48, p, col);
        p[0] += adv + 1;
        s++;
    }
}
