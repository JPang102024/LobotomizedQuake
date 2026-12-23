typedef struct { int a0, a1, s0, s1, a2, a3, s2, s3; short h[4]; } vdp_c_t;
extern int D_06064e50, *D_06064e5c, D_060cd6c0[2], D_060ce458[2], D_060ce428[2], D_060ce430[2];
extern vdp_c_t D_060ce580;
extern void func_06042dd0();

static __inline__ void shift(int *p, int x, int y)
{
    p[17] += x;
    p[18] += y;
}

/* move the selected VDP2 scroll screen by (x, y, z) */
void func_0603f800(int x, int y, int z)
{
    switch (D_06064e50) {
    case 4:
        D_060ce580.a0 += x;
        D_060ce580.a1 += y;
        break;
    case 8:
        D_060ce580.a2 += x;
        D_060ce580.a3 += y;
        break;
    case 16:
        D_060ce580.h[0] += x >> 16;
        D_060ce580.h[1] += y >> 16;
        break;
    case 32:
        D_060ce580.h[2] += x >> 16;
        D_060ce580.h[3] += y >> 16;
        break;
    case 1:
        shift(D_06064e5c, x, y);
        if (D_060cd6c0[0] && (!D_060ce458[0] || !D_060ce428[0]))
            D_060ce430[0] += z;
        else
            D_060ce430[0] = 0;
        if (D_060ce430[0])
            func_06042dd0(0, 0, 0);
        break;
    case 2:
        shift(D_06064e5c + 26, x, y);
        if (D_060cd6c0[1] && (!D_060ce458[1] || !D_060ce428[1]))
            D_060ce430[1] += z;
        else
            D_060ce430[1] = 0;
        if (D_060ce430[1])
            func_06042dd0(0, 0, 0);
        break;
    }
}
