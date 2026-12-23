#include "ENT.H"
typedef struct { short x, y, shade; } pt_t;
typedef struct { short a[5], flags, pad[3], quad0, quad1; unsigned short vert0, vert1; short pad2; } sect_t;     /* 28 bytes */
typedef struct { short x, y; } pos_t;
typedef struct { short c[4]; } gour_t;
typedef struct { unsigned char v[4], pic; } quad_t;
extern quad_t *D_06074580;
extern int D_0606935c;
extern char D_0606925c[16][16];
extern short D_06061b90[];
extern void func_0604c4e4(), func_0603caa8();
extern void func_06018900(quad_t *, int *, int, int, int);
extern void func_060357c8(int, short, pos_t *, int);

/* draw a sector's rippling liquid */
void func_06019130(sect_t *s, int m, short *clip)
{
    vec_t v;
    pos_t xy[4];
    vec_t w;
    gour_t c;
    pt_t p[512];
    int l[4];
    int i, j, k, f, a, col;

    D_0606935c = 5;
    if (s->quad0 < 0)
        return;
    for (j = s->vert0, k = 0; j <= s->vert1; k++, j++) {
        func_060125ec(j, &v);
        p[k].shade = D_06061b90[D_0606925c[((unsigned)v.x >> 22) & 15][((unsigned)v.z >> 22) & 15]];
        func_0604c4e4(m, &v, &w);
        if (w.z > 0x140000)
            p[k].shade &= 0x7fff;
        func_0603caa8(&w, xy);
        p[k].x = xy[0].x;
        p[k].y = xy[0].y;
    }
    for (i = s->quad0; i <= s->quad1; i++) {
        a = 0;
        f = 0x8000;
        for (j = 0; j < 4; j++) {
            k = D_06074580[i].v[j];
            c.c[j] = p[k].shade;
            f &= (unsigned short)p[k].shade;
            a |= (unsigned short)p[k].shade;
            xy[j].x = p[k].x;
            xy[j].y = p[k].y;
        }
        if (s->flags & 0x80)
            col = 0x8426;
        else if (s->flags & 4)
            col = 0x8ca4;
        else if (s->flags & 0x2000)
            col = 0x84c1;
        else
            col = 0x9463;
        if (a & 0x8000) {
            for (j = 0; j < 4; j++)
                {
                k = D_06074580[i].v[j];
                l[j] = p[k].shade & 31;
            }
            func_06018900(&D_06074580[i], l, m, s->vert0, col);
        } else if (!f) {
            if (func_060177e4(xy, clip))
                func_060357c8(0x4ec, col, xy, &c);
        }
    }
}
