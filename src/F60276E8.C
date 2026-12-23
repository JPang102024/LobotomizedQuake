#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_06063fe4[];
extern void func_06027398();

/* make something to pick up at a place, brightly lit */
ent_t *func_060276e8(int sect, int x, int y, int z, int size)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06027398, size, 1);

    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, 0, 39, e);
    func_0602a684(e, D_060b1540);
    e->f20 = (int)D_06063fe4;
    e->info->pos.x = x;
    e->info->pos.y = y;
    e->info->pos.z = z;
    e->f32 = 0;
    e->f28 = e->info->pos.y;
    *(int *)&e->path[0] = 0;
    *(int *)&e->path[4] = 0;
    e->info->s74 = -0x4211;
    func_06036d28(e, 0);
    *(int *)&e->path[2] = 1;
    e->info->flags |= 0x80000;
    return e;
}
