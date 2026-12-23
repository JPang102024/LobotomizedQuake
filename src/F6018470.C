#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { unsigned short v; char pad[24]; short nx, ny, nz; } edge_t;
extern int D_060b09f0, D_06069ba0;
extern vec_t *D_06069b64[];
extern char D_06069de4[];

/* which lights lie within 64 units of the edge's plane */
void func_06018470(edge_t *e)
{
    vec_t v;
    int i, d;

    func_060125ec(e->v, &v);
    D_060b09f0 = 0;
    for (i = 0; i < D_06069ba0; i++) {
        vec_t *p = D_06069b64[i];

        d = ((p->x - v.x) >> 16) * e->nx + ((p->y - v.y) >> 16) * e->ny + ((p->z - v.z) >> 16) * e->nz;
        d <<= 2;
        if (d < -0x1000000 || d > 0x1000000)
            D_06069de4[i] = 0;
        else {
            D_06069de4[i] = 1;
            D_060b09f0++;
        }
    }
}
