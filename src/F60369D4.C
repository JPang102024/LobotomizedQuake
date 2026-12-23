#include "ENT.H"
#include "PAD.H"

/* one time in two, let something appear above e */
void func_060369d4(ent_t *e)
{
    int s, x, y, z;

    if (func_0601312c() & 1) {
        z = e->info->pos.z;
        s = y = e->info->pos.y;
        x = e->info->pos.x;
        y += 0x200000;
        s = e->info->sect;
        func_0601f68c(s, x, y, z, (func_0601312c() & 64) ? 33 : 32);
    }
}
