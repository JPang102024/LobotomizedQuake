#include "VDPCMD.H"
typedef struct { short c[4]; } gour_t;
extern int D_0606e9f4, D_0606e9f8, D_0606e9e8, D_0606b7d8, D_0606b7d0;
extern gour_t D_0606ea00[256];

static __inline__ void gour_flush(void)
{
    if (D_0606e9f4 + D_0606e9f8 > D_0606e9e8)
        D_0606e9f4 = D_0606e9e8 - D_0606e9f8;
    func_06034704(D_0606ea00, D_0606b7d8 + 0x25c00000, D_0606e9f4 << 3);
    D_0606b7d8 += D_0606e9f4 << 3;
    D_0606e9f8 += D_0606e9f4;
    D_0606e9f4 = 0;
}

static __inline__ int gour_alloc(short *c)
{
    short *d;
    int n;

    if (D_0606e9f4 == 256)
        gour_flush();
    D_0606ea00[D_0606e9f4] = *(gour_t *)c;
    return (D_0606b7d8 >> 3) + D_0606e9f4++;
}

extern int D_0606b7e0[];

/* queue picture n: unscaled at p[0],p[1] with size p[2],p[3], or stretched between two corners */
void func_06035304(short flags, short mode, short colour, short n, short *p, short *shade)
{
    cmd_t *c = cmd_alloc();

    c->r[0] = flags | 1;
    *(int *)&c->r[4] = D_0606b7e0[n];
    c->r[2] = mode;
    if ((mode & 56) == 8)
        c->r[3] = (D_0606b7d0 + (colour << 5)) >> 3;
    else
        c->r[3] = colour;
    if (flags & 0xf00) {
        c->r[6] = p[0];
        c->r[7] = p[1];
        c->r[8] = p[2];
        c->r[9] = p[3];
    } else {
        c->r[6] = p[0];
        c->r[7] = p[1];
        c->r[10] = p[2];
        c->r[11] = p[3];
    }
    if (!shade)
        c->r[14] = 0;
    else
        c->r[14] = gour_alloc(shade);
}
