#include "ENT.H"
#include "PAD.H"

/* how high sector a is, from floor to ceiling */
int func_0601328c(int a)
{
    vec_t v;
    int lo;

    v.x = 0;
    v.y = 0;
    v.z = 0;
    lo = func_06012730(a, &v);
    return (func_0601261c(a, &v) - lo) >> 16;
}
