#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { unsigned short v[4]; short pad[9], nx, ny, nz, pad2[4]; } wall_t;
typedef struct { short x, y, z, w; } vtx_t;
extern wall_t *D_0607459c;
extern sector_t *D_060745b8;
extern vtx_t *D_060745a0;

static __inline__ void vertex(int n, vec_t *v)
{
    v->x = D_060745a0[n].x << 16;
    v->y = D_060745a0[n].y << 16;
    v->z = D_060745a0[n].z << 16;
}

/* height of p over sector n's floor plane */
int func_0601261c(int n, vec_t *p)
{
    vec_t v;
    wall_t *w;
    int i, d;

    for (i = D_060745b8[n].first; i <= D_060745b8[n].last; i++)
        if (D_0607459c[i].ny > 0)
            break;
    if (i > D_060745b8[n].last)
        return 0;
    w = &D_0607459c[i];
    if (w->ny == 0x4000) {
        if (i) ;
        goto flat;
    }
    {
        vertex(w->v[0], &v);
        d = ((p->x - v.x) >> 16) * (w->nx << 2) + ((p->z - v.z) >> 16) * (w->nz << 2);
        d = p->y - (v.y - func_0604c5c4(d, w->ny << 2));
        return d;
    }
flat:
        return p->y - (D_060745a0[w->v[0]].y << 16);
}
