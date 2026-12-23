#include "READ16.H"
static __inline__ char read8(void)
{
    return D_06074594[D_0606a490++];
}

typedef struct { int n; int x, y, z, ang; char a, b; } parm_t;

/* read what most things need: sector, place, direction, two bytes of settings */
parm_t *func_0602aa50(parm_t *p)
{
    p->n = read16();
    p->x = read16() << 16;
    p->y = read16() << 16;
    p->z = read16() << 16;
    p->ang = func_06013018(read16() * 0x1680);
    p->a = read8();
    p->b = read8();
    return p;
}
