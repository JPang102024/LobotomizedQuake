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

typedef struct { int xy[4]; short shade[4]; short pad, flags; } spr_t;
extern int D_0606b7e0[];

/* queue sprite n with the corners and shading in s */
void func_06034d54(spr_t *s, int n)
{
    cmd_t *c = cmd_alloc();
    int *d;
    int i;
    short *shade;

    c->r[0] = s->flags | 2;
    *(int *)&c->r[4] = D_0606b7e0[(short)n];
    c->r[2] = 0x148c;
    c->r[3] = D_0606b7d0 >> 3;
    c->r[2] |= 64;
    c->r[3] = c->r[4];
    c->r[4] += 4;
    d = (int *)&c->r[6];
    i = 3;
    d[0] = s->xy[0];
    i--;
    d[1] = s->xy[1];
    i--;
    d[2] = s->xy[2];
    i--;
    d[3] = s->xy[3];
    shade = s->shade;
    if (!shade)
        c->r[14] = 0;
    else
        c->r[14] = gour_alloc(shade);
}
