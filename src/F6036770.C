#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
static __inline__ int norm(int a)
{
    if (a > 0xb40000)
        a -= 0x1680000;
    if (a < -0xb40000)
        a += 0x1680000;
    return a;
}

/* which of 8 views of i does a viewer at v see? */
int func_06036770(info_t *i, vec_t *v)
{
    int a = func_0601282c(i->pos.x - v->x, i->pos.z - v->z);

    a += -0xb40000;
    a -= i->f32;
    if (a > 0xb40000)
        a -= 0x1680000;
    if (a < -0xb40000)
        a += 0x1680000;

    if (a < 0) {
        if (a > -0x170000)
            return 0;
        if (a > -0x440000)
            return 7;
        if (a > -0x710000)
            return 6;
        if (a > -0x9e0000)
            return 5;
        return 4;
    } else {
        if (a < 0x170000)
            return 0;
        if (a < 0x440000)
            return 1;
        if (a < 0x710000)
            return 2;
        if (a < 0x9e0000)
            return 3;
        return 4;
    }
}
