#include "ENT.H"
typedef struct { unsigned short v[4]; short next, flags, a12, quad, a16, a18, a20; unsigned short a22, a24; short nx, ny, nz; int d; int *obj; } wall_t;   /* 40 bytes */
typedef struct { short clip[4]; int z; short s12, flags; int pad[11]; } view_t;    /* 60 bytes */
typedef struct { short a[6], first, last, flags, pad[4]; char light, text; } sect_t;     /* 28 bytes */
typedef struct { short x, y; } pos_t;
typedef struct { int pad[11]; } grid_t;     /* 44 bytes */
typedef struct { int xy[4]; short shade[4]; short pic, flags; } spr_t;          /* 28 bytes */
extern sect_t *D_060745b8;
extern wall_t *D_0607459c;
extern view_t D_060a1f90[];
extern grid_t *D_0607458c;
extern spr_t *D_06063d80;
extern info_t *D_06074b74;
extern int D_06063d70, D_06063d6c, D_06085770, D_06063d78, D_06063d74;
extern short D_06069252, D_06069250, D_0606924e, D_0606924c, D_060a0180, D_060847c0, D_06085778, D_060a1138;
extern void func_060125ec(), func_0604c4e4(), func_060178d0(), func_0603caa8(), func_06019130(), func_0601852c(), func_060194c4(), func_0601983c(), func_06018470(), func_06018c14(), func_06018f4c();

/* put a wall in the other processor's list */
static __inline__ void later(wall_t *w)
{
    D_06063d80[D_06085770].pic = -2;
    D_06063d80[D_06085770].shade[0] = w - D_0607459c;
    D_06085770++;
}

/* draw the walls of sector n that face the player; slave: this is the second processor */
void func_06019a48(int n, void *view, int slave)
{
    pos_t p[4];
    vec_t v[4], t[4], u[4];
    sect_t *s;
    wall_t *w;
    int i, d, k;

    s = &D_060745b8[n];
    s->flags |= 4;
    if (slave)
        D_06063d70 = s->light;
    else
        D_06063d6c = s->light;
    for (i = s->first; i <= s->last; i++) {
        w = &D_0607459c[i];
        if (w->flags & 2)
            continue;
        func_060125ec(w->v[0], &v[0]);
        d = ((D_06074b74->pos.x - v[0].x) >> 16) * w->nx + ((D_06074b74->pos.y - v[0].y) >> 16) * w->ny + ((D_06074b74->pos.z - v[0].z) >> 16) * w->nz;
        d <<= 2;
        if (d < 0)
            continue;
        func_060125ec(w->v[1], &v[1]);
        func_060125ec(w->v[2], &v[2]);
        func_060125ec(w->v[3], &v[3]);
        for (k = 0; k < 4; k++)
            func_0604c4e4(view, &v[k], &t[k]);
        if (!(w->flags & 0x200) && t[0].z <= 0x1fffff && t[1].z <= 0x1fffff && t[2].z <= 0x1fffff && t[3].z <= 0x1fffff)
            continue;
        if (t[0].z <= 0x1fffff || t[1].z <= 0x1fffff || t[2].z <= 0x1fffff || t[3].z <= 0x1fffff) {
            func_060178d0(t, u, 0x200000);
            for (k = 0; k < 4; k++)
                func_0603caa8(&u[k], &p[k]);
        } else
            for (k = 0; k < 4; k++)
                func_0603caa8(&t[k], &p[k]);
        if (!func_060177e4(p, &D_060a1f90[n]))
            continue;
        if (w->flags & 0x200) {
            if (slave)
                later(w);
            else
                func_06019130(w, view, &D_060a1f90[n]);
        } else if (w->flags & 0x2084) {
            if (slave)
                later(w);
            else
                func_06019130(w, view, &D_060a1f90[n]);
        } else if (w->flags & 0x40) {
            if (slave) {
                for (k = 0; k < 4; k++) {
                    if (p[k].x < D_06069252)
                        D_06069252 = p[k].x;
                    if (p[k].y < D_06069250)
                        D_06069250 = p[k].y;
                    if (p[k].x > D_0606924e)
                        D_0606924e = p[k].x;
                    if (p[k].y > D_0606924c)
                        D_0606924c = p[k].y;
                }
            } else {
                for (k = 0; k < 4; k++) {
                    if (p[k].x < D_060a0180)
                        D_060a0180 = p[k].x;
                    if (p[k].y < D_060847c0)
                        D_060847c0 = p[k].y;
                    if (p[k].x > D_06085778)
                        D_06085778 = p[k].x;
                    if (p[k].y > D_060a1138)
                        D_060a1138 = p[k].y;
                }
            }
        } else if (slave) {
            if (D_060745b8[n].flags & 1)
                D_06063d78 = (i & 31) + 1;
            else
                D_06063d78 = 0;
            func_0601852c(w);
            if (w->a16 >= 0 && (d > 0x1000000 || (t[0].z > 0x1000000 && t[1].z > 0x1000000 && t[2].z > 0x1000000 && t[3].z > 0x1000000)))
                func_060194c4(w, view, &D_060a1f90[n], &D_0607458c[w->a16]);
            else if (w->quad >= 0)
                func_060194c4(w, view, &D_060a1f90[n], &D_0607458c[w->quad]);
            if (w->a24 > w->a22)
                func_0601983c(w, view, &D_060a1f90[n]);
        } else {
            if (D_060745b8[n].flags & 1)
                D_06063d74 = (i & 31) + 1;
            else
                D_06063d74 = 0;
            func_06018470(w);
            if (w->a16 >= 0 && (d > 0x1000000 || (t[0].z > 0x1000000 && t[1].z > 0x1000000 && t[2].z > 0x1000000 && t[3].z > 0x1000000)))
                func_06018c14(w, view, &D_060a1f90[n], &D_0607458c[w->a16]);
            else if (w->quad >= 0)
                func_06018c14(w, view, &D_060a1f90[n], &D_0607458c[w->quad]);
            if (w->a24 > w->a22)
                func_06018f4c(w, view, &D_060a1f90[n]);
        }
    }
}
