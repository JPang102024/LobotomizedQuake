#include "ENT.H"
typedef struct { unsigned short first; unsigned char w, h; unsigned short vert; short pad; vec_t a, b, pos; } grid_t;     /* 44 bytes */
typedef struct { int xy; short shade; short pad; } point_t;
typedef struct { int m[12]; } mat_t;
extern int D_06063d74, D_060b09f0, D_06063d6c;
extern unsigned short D_0609fd60[][33];
extern char *D_06074590;
extern unsigned short func_060185e8();
extern void func_0604c4e4(), func_0603cb6c();
extern void func_06034efc(short, int *, short *, int);

#define CORNER(i, p) shade[i] = (p)->shade; f &= (unsigned short)(p)->shade; xy[i] = (p)->xy;

/* draw a grid of tiles */
void func_06018c14(int unused, mat_t *view, short *clip, grid_t *g)
{
    int xy[4];
    short shade[4];
    point_t buf[512];
    vec_t v0, v1, v2;
    mat_t m;
    int w, h, tile, i, j, f, vert;
    int cached;
    short pic;
    point_t *p;

    w = g->w;
    h = g->h;
    cached = pic = -1;
    vert = g->vert;
    m = *view;
    func_0604c4e4(view, &g->pos, &v0);
    m.m[3] = 0;
    m.m[7] = 0;
    m.m[11] = 0;
    func_0604c4e4(&m, &g->a, &v1);
    func_0604c4e4(&m, &g->b, &v2);
    func_0603cb6c(v1.x, v1.y, v1.z, vert, h + 1, w + 1, v0, v2, buf, D_060b09f0 || D_06063d74 ? func_060185e8 : 0, D_0609fd60[D_06063d6c]);
    tile = g->first;
    p = buf;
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
            if (!f && func_060177e4(xy, clip)) {
                if ((D_06074590[tile + 1] & 255) != cached) {
                    cached = (unsigned char)D_06074590[tile + 1];
                    pic = func_06016c40((D_06074590[tile + 1] & 255));
                }
                func_06034efc(pic, xy, shade, D_06074590[tile] & 48);
            }
            tile += 2;
        }
        p++;
    }
}
