#include "ENT.H"
#include "PAD.H"
extern info_t *D_0607e120[];

/* nearest entity in sector n hit by the ray, other than 'self' */
info_t *func_0602c2b8(info_t *self, int a, int b, int n, int *out)
{
    info_t *i, *hit = 0;
    int best = 0x75300000, t;

    for (i = D_0607e120[n]; i; i = i->next) {
        if (i == self)
            continue;
        if (func_0602bfac(a, b, i, &t) && t < best) {
            best = t;
            hit = i;
        }
    }
    if (hit)
        *out = best;
    return hit;
}
