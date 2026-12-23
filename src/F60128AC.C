#include "PAD.H"
/* approximate vector length: |x|+|y|+|z| - min/2 */
int func_060128ac(int x, int y, int z)
{
    int m;

    if (x < 0) x = -x;
    if (y < 0) y = -y;
    if (z < 0) z = -z;
    if (x < y)
        m = x;
    else
        m = y;
    if (z < m)
        m = z;
    return x + y + z - (m >> 1);
}

MORE_FOLLOWS
