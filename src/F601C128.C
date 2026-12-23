#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "FIXED.H"
typedef struct { int first, f4, n, f12, scale, pad[8]; } model_t;
extern int D_060b0a04, D_060a1790[];
extern model_t *D_060b09f8;
extern struct { char x, y, z; } *D_060b0a28;

static __inline__ int length(vec_t *v)
{
    return func_06012d04(FIXED_MUL(v->x, v->x) + FIXED_MUL(v->y, v->y) + FIXED_MUL(v->z, v->z), 16);
}

/* bounding radius of every model */
void func_0601c128(void)
{
    vec_t v;
    int i, j, d, max;
    model_t *m;

    for (i = 0; i < D_060b0a04; i++) {
        m = &D_060b09f8[i];
        max = 0;
        for (j = m->first; j <= m->first + m->n; j++) {
            v.x = D_060b0a28[j].x * m->scale;
            v.y = D_060b0a28[j].y * m->scale;
            v.z = D_060b0a28[j].z * m->scale;
            d = length(&v);
            if (d > max)
                max = d;
        }
        D_060a1790[i] = max;
    }
}
