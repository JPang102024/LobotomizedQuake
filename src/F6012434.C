extern char D_06065f74[][256];
extern short D_06065974[][256];
extern void func_06034b9c(int, short, short, short, short *, short *);

/* draw string s shaded from colour a (top) to b (bottom) */
void func_06012434(int x, int y, int font, unsigned short a, unsigned short b, unsigned char *s)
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
        if (D_06065f74[font][*s]) {
            func_06034b9c(0, 0x8c, font, D_06065974[font][*s], p, col);
            p[0] += D_06065f74[font][*s] + 1;
        }
        s++;
    }
}
