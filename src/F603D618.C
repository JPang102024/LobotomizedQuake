extern short D_060c3e00[];
extern int D_060c7020[], D_060c71f0;
extern void func_06034b9c(int, short, short, short, short *, short *);

/* draw a text in the large letters; adv = how far apart */
void func_0603d618(int x, int y, unsigned char *s, int adv, int flags)
{
    short p[2];

    p[0] = x;
    p[1] = y;
    while (*s) {
        if (*s <= D_060c71f0 + 48) {
            func_06034b9c(0, flags | 0x88, D_060c7020[*s - 48], D_060c3e00[1] + *s - 48, p, 0);
            p[0] += adv + 1;
        }
        s++;
    }
}
