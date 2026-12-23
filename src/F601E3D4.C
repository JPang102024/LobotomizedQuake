#include "ENT.H"
#include "PAD.H"
extern void func_0602a810(), func_0603e818();

/* a dead monster disappears in a puff of sparks */
void func_0601e3d4(ent_t *e)
{
    vec_t v;

    v = e->info->pos;
    v.y -= e->info->radius >> 1;
    func_0602a810(e);
    func_0603e818(&v, e->info->sect);
}
