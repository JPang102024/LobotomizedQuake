#include "VDPCMD.H"

/* user clipping: whole screen */
void func_06035680(void)
{
    cmd_t *c = cmd_alloc();

    c->r[0] = 9;
    c->r[10] = 319;
    c->r[11] = 239;
}
