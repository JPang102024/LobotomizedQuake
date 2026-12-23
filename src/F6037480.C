#include "ENT.H"
extern unsigned short func_0601312c();
/* start a grapple/laser segment from a towards b */
void func_06037480(vec_t *a, vec_t *b, vec_t *pos, vec_t *step, int lift, int shift)
{
    int n = func_060128ac(a->x - b->x, a->y - b->y, a->z - b->z) >> shift;

    *pos = *a;
    pos->y += lift;
    step->x = func_0604c5c4(b->x - pos->x, n);
    step->y = func_0604c5c4(b->y - pos->y, n);
    step->z = func_0604c5c4(b->z - pos->z, n);
    pos->x += step->x;
    pos->y += step->y;
    pos->z += step->z;
}

/* does nothing */
void func_0603752c(void)
{
}
