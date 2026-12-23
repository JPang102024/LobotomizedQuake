#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { unsigned short v; char pad[24]; short nx, ny, nz; char pad2[8]; } edge_t;
extern sector_t *D_060745b8;
extern edge_t *D_0607459c;

/* is point p inside sector n? */
int func_06015408(vec_t *p, int n)
{
    sector_t *s = &D_060745b8[n];
    vec_t v;
    edge_t *e;
    int j, d;

    for (j = s->first; j <= s->last; j++) {
        e = &D_0607459c[j];
        func_060125ec(e->v, &v);
        d = ((p->x - v.x) >> 16) * (e->nx << 2) + ((p->y - v.y) >> 16) * (e->ny << 2) + ((p->z - v.z) >> 16) * (e->nz << 2);
        if (d < -0x4000)
            return 0;
    }
    return 1;
}
