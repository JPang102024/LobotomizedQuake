extern char D_06065f74[][256];
extern short D_06065974[][256];
extern void func_06034b9c(int, short, short, short, short *, short *);

/* draw n characters of s */
void func_06012234(int x, int y, int font, unsigned char *s, int n)
{
    short p[2];

    p[0] = x;
    p[1] = y;
    while (n) {
        if (D_06065f74[font][*s]) {
            func_06034b9c(0, 0x488, font, D_06065974[font][*s], p, 0);
            p[0] += D_06065f74[font][*s] + 1;
        }
        s++;
        n--;
    }
}
