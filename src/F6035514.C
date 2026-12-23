#include "VDPCMD.H"

/* local coordinates */
void func_06035514(short x, short y)
{
    cmd_t *c = cmd_alloc();

    c->r[0] = 10;
    c->r[6] = x;
    c->r[7] = y;
}
