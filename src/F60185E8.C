#include "ENT.H"
extern int D_06063d74, D_060b09f0, D_06063d6c, D_06069ba0;
extern char D_0606925c[], D_06069de4[];
extern unsigned short D_0609fd60[][33];
extern vec_t D_06069bac[], D_06069c64[];
#define SQ(x) ((x) * (x))

/* colour of a point with light level l, adding the moving lights near it */
unsigned short func_060185e8(char l, vec_t *p)
{
    unsigned c;
    int r, g, b, i, d, t, n;

    n = D_06063d74;
    if (n) {
        l += (D_0606925c[n] - 14) >> 1;
        if (l > 31)
            l = 31;
        if (l < 0)
            l = 0;
        D_06063d74 = (unsigned char)(n + 7);
        if (D_06063d74 == 0)
            D_06063d74 = 1;
    }
    if (!D_060b09f0)
        return D_0609fd60[D_06063d6c][l];
    c = D_0609fd60[D_06063d6c][l];
    r = c & 31;
    g = (c >> 5) & 31;
    b = (c >> 10) & 31;
    for (i = 0; i < D_06069ba0; i++) {
        if (D_06069de4[i]) {
            d = 0x10000 - (SQ((p->x - D_06069bac[i].x) >> 16) + SQ((p->y - D_06069bac[i].y) >> 16)
                           + SQ((p->z - D_06069bac[i].z) >> 16));
            if (d > 0) {
                d >>= 11;
                t = d - D_06069c64[i].x;
                if (t > 0)
                    r += t;
                t = d - D_06069c64[i].y;
                if (t > 0)
                    g += t;
                d -= D_06069c64[i].z;
                if (d > 0)
                    b += d;
            }
        }
    }
    if (r > 31)
        r = 31;
    if (g > 31)
        g = 31;
    if (b > 31)
        b = 31;
    return 0x8000 | (b << 10) | (g << 5) | r;
}
