#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern char D_06065f74[][256];
extern short D_06065974[][256], D_06061b90[];
extern void func_06034b9c(int, short, short, short, short *, short *);

/* text with a brightness wave centred on character t */
void func_06012350(int x, int y, int font, int t, unsigned char *s)
{
    short p[2], col[4];
    int i, v;

    p[0] = x;
    p[1] = y;
    for (i = 0; *s; s++, i++) {
        if (D_06065f74[font][*s]) {
            v = t - i;
            if (v < 0)
                v = -v;
            v = 31 - v * 3;
            if (v < 16)
                v = 16;
            col[0] = D_06061b90[v];
            col[1] = D_06061b90[v];
            col[2] = D_06061b90[v];
            col[3] = D_06061b90[v];
            func_06034b9c(0, 140, font, D_06065974[font][*s], p, col);
            p[0] += D_06065f74[font][*s] + 1;
        }
    }
}
