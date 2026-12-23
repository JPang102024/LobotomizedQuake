#include "ENT.H"
#include "PAD.H"
typedef struct { short obj, first, last, v0, v1, sect, dx, dy, dz; } move_t;     /* 18 bytes */
typedef struct { unsigned short first; unsigned char n, pad; } run_t;
typedef struct { unsigned short v[4]; short sect, flags, a12, quad, a16, first, last, a22, a24, nx, ny, nz; int d; int *obj; } wall_t;   /* 40 bytes */
typedef struct { int pad[8]; vec_t pos; } grid_t;     /* 44 bytes */
extern int D_06063bfc, D_06074598;
extern move_t *D_060745b4;
extern run_t *D_060745ac;
extern v8_t *D_060745a0;
extern wall_t *D_0607459c;
extern grid_t *D_0607458c;
extern short *D_06074588;
extern info_t *D_0607e120[], *D_06074b74;

/* Carry out the moves that doors, lifts and platforms have asked for in this step. Each moving part of
   the level has a list of corner points, walls and one floor that move with it. */
void func_06014f00(void)
{
    vec_t v;
    int i, j, k, n, t;
    move_t *m;
    wall_t *w;
    info_t *o;

    if (!D_06063bfc)
        return;
    D_06063bfc = 0;
    for (i = 0; i < D_06074598; i++) {
        m = &D_060745b4[i];
        if (!m->dy && !m->dx && !m->dz)
            continue;
        /* its corner points */
        for (j = D_060745b4[i].v0; j <= D_060745b4[i].v1; j++)
            for (k = D_060745ac[j].first; k < D_060745ac[j].n + D_060745ac[j].first; k++) {
                D_060745a0[k].b += m->dy;
                D_060745a0[k].a += m->dx;
                D_060745a0[k].c += m->dz;
            }
        /* its walls: also the grids they are drawn with, and how far they are from the middle of the level */
        for (j = D_060745b4[i].first; j <= D_060745b4[i].last; j++) {
            n = D_06074588[j];
            w = &D_0607459c[n];
            if (w->quad != -1) {
                grid_t *g = &D_0607458c[w->quad];
                g->pos.y += m->dy << 16;
                g->pos.x += m->dx << 16;
                g->pos.z += m->dz << 16;
            }
            if (D_0607459c[n].a16 != -1) {
                grid_t *g = &D_0607458c[D_0607459c[n].a16];
                g->pos.y += m->dy << 16;
                g->pos.x += m->dx << 16;
                g->pos.z += m->dz << 16;
            }
            if ((m->dx && w->nx) || (m->dy && w->ny) || (m->dz && w->nz)) {
                func_060125ec(w->v[0], &v);
                w->d = -func_060177b8(&v, &w->nx);
            }
        }
        /* everything that stands on it goes along */
        t = D_060745b4[i].sect;
        if (t != -1) {
            for (o = D_0607e120[t]; o; o = o->next)
                if (o->s72 == t && o != D_06074b74) {
                    o->pos.y += m->dy << 16;
                    o->pos.x += m->dx << 16;
                    o->pos.z += m->dz << 16;
                }
            if (D_06074b74->s72 == t) {
                D_06074b74->pos.y += m->dy << 16;
                D_06074b74->pos.x += m->dx << 16;
                D_06074b74->pos.z += m->dz << 16;
            }
        }
        /* done */
        m->dy = 0;
        m->dx = 0;
        m->dz = 0;
    }
}
MORE_FOLLOWS
