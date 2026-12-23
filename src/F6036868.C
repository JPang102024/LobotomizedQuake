#include "ENT.H"
#include "PAD.H"

/* the direction from a to b */
int func_06036868(ent_t *a, ent_t *b)
{
    int dx = b->info->pos.x - a->info->pos.x;
    int dz = b->info->pos.z - a->info->pos.z;

    return func_0601282c(dx, dz);
}
