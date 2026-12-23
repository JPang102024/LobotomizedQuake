#include "ENT.H"
typedef struct { unsigned short first; unsigned char w, h; unsigned short vert; short pad; vec_t a, b, pos; } grid_t;     /* 44 bytes */
typedef struct { int xy; short shade; short pad; } point_t;
typedef struct { int m[12]; } mat_t;
typedef struct { int xy[4]; short shade[4]; short pic, flags; } spr_t;          /* 28 bytes */
extern int D_06069df4, D_06063d78, D_06063d70, D_06085770;
extern point_t *D_06063d84;
extern spr_t *D_06063d80;
extern unsigned short D_0609fd60[][33];
extern char *D_06074590;
extern unsigned short func_06018774();
extern void func_0604c4e4(), func_0603cb6c();

#define CORNER(i, p) q->shade[i] = (p)->shade; f &= (unsigned short)(p)->shade; q->xy[i] = (p)->xy;

/* slave CPU: transform a grid of tiles and put the visible ones in the list */
void func_060194c4(int unused, mat_t *view, short *clip, grid_t *g)
{
    vec_t v0, v1, v2;
    mat_t m;
    int j, w, h, tile, i, f, vert;
    point_t *p;
    spr_t *q;

    w = g->w;
    h = g->h;
    if (h * w + D_06085770 + 50 > 1300)
        return;
    vert = g->vert;
    m = *view;
    func_0604c4e4(view, &g->pos, &v0);
    m.m[3] = 0;
    m.m[7] = 0;
    m.m[11] = 0;
    func_0604c4e4(&m, &g->a, &v1);
    func_0604c4e4(&m, &g->b, &v2);
    func_0603cb6c(v1.x, v1.y, v1.z, vert, h + 1, w + 1, v0.x, v0.y, v0.z, v2.x, v2.y, v2.z, D_06063d84, D_06069df4 || D_06063d78 ? func_06018774 : 0, D_0609fd60[D_06063d70]);
    q = &D_06063d80[D_06085770];
    p = D_06063d84;
    tile = g->first;
    for (j = h; j; j--) {
        for (i = w; i; i--) {
            f = 0x8000;
            if (!(D_06074590[tile] & 1)) {
                CORNER(0, p)
                p++;
                CORNER(1, p)
                p += (w + 1);
                CORNER(2, p)
                p--;
                CORNER(3, p)
                p -= w;
            } else {
                CORNER(0, p)
                p++;
                CORNER(3, p)
                p += (w + 1);
                CORNER(2, p)
                p--;
                CORNER(1, p)
                p -= w;
            }
            q->flags = D_06074590[tile] & 0xf0;
            q->pic = (unsigned char)D_06074590[tile + 1];
            if (f || !func_060177e4(q, clip)) {
                tile += 2;
                continue;
            }
            D_06085770++;
            q++;
            tile += 2;
        }
        p++;
    }
}
