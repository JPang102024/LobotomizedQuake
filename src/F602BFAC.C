#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "FIXED.H"
#define HI(x) ((x) >> 16)

/* does the ray org + t*dir hit i's sphere? distance goes to *out */
int func_0602bfac(vec_t *dir, vec_t *org, info_t *i, int *out)
{
    vec_t v;
    int d, m;

    if (i->flags & 2)
        return 0;
    v.x = i->pos.x - org->x;
    v.y = i->pos.y - org->y;
    v.z = i->pos.z - org->z;
    d = func_0604c604(dir, &v);
    if (d < 0)
        return 0;
    if (HI(v.x) * HI(v.x) + HI(v.y) * HI(v.y) + HI(v.z) * HI(v.z) - HI(d) * HI(d) > HI(i->radius2) * 4)
        return 0;
    m = i->radius2 - (func_0604c604(&v, &v) - FIXED_MUL(d, d));
    if (m < 0)
        return 0;
    *out = d - func_06012d04(m, 16);
    if (*out < 0)
        return 0;
    return 1;
}
