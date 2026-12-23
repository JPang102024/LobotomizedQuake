#include "ENT.H"
#include "PAD.H"

/* turn a to face b */
int func_0603683c(ent_t *a, ent_t *b)
{
    int dx = b->info->pos.x - a->info->pos.x;
    int dz = b->info->pos.z - a->info->pos.z;

    a->info->f32 = func_0601282c(dx, dz);
    return 0;
}
