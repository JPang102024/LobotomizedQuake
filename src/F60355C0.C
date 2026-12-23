#include "VDPCMD.H"

/* system clipping / window rectangle */
void func_060355c0(short *r)
{
    cmd_t *c = cmd_alloc();

    c->r[0] = 8;
    c->r[6] = r[0];
    c->r[7] = r[1];
    c->r[10] = r[2];
    c->r[11] = r[3];
}
