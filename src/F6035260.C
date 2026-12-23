#include "VDPCMD.H"
extern void func_06043f48();

/* add a finished command to the drawing list */
void func_06035260(cmd_t *c)
{
    func_06043f48(cmd_alloc(), c, 32);
}
