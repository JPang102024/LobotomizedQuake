#include "ENT.H"
int func_060177b8(int a, short *s)
{
    vec_t v;

    v.x = s[0] << 2;
    v.y = s[1] << 2;
    v.z = s[2] << 2;
    return func_0604c604(a, &v);
}
