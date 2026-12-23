#include "ENT.H"

/* how far a is from b */
int func_060368b8(vec_t *a, vec_t *b)
{
    return func_060128ac(a->x - b->x, a->y - b->y, a->z - b->z);
}
