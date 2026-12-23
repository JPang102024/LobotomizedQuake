#include "ENT.H"
#include "PAD.H"

/* how steep the line from a to b is, in degrees * 65536 */
int func_06036734(vec_t *a, vec_t *b)
{
    int d = func_0601287c(b->x - a->x, 0, b->z - a->z);

    d <<= 16;
    return func_0601282c(d, b->y - a->y);
}
