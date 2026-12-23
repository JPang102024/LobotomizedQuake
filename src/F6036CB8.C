#include "ENT.H"
#include "PAD.H"
/* turn a towards b by at most 'step' when the angle is off by more than 'slack' */
void func_06036cb8(ent_t *a, ent_t *b, int slack, int step)
{
    int d = func_0601282c(b->info->pos.x - a->info->pos.x, b->info->pos.z - a->info->pos.z);

    d -= a->info->f32;
    d = func_06013018(d);
    if (d < -slack)
        a->info->f32 = func_06013018(a->info->f32 - step);
    if (d > slack)
        a->info->f32 = func_06013018(a->info->f32 + step);
}
