#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_06064018[];
extern void func_06027bac();

/* make those */
ent_t *func_06027c00(int sect, int x, int y, int z, int size)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06027bac, size, 1);
    int r;

    if (e == 0)
        return 0;
    r = 0x100000;
    e->info = (info_t *)func_060134a4(sect, r, 0x10000, 0, 0, 167, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->f36 = 20000;
    e->f20 = (int)D_06064018;
    e->info->pos.x = x;
    e->info->pos.y = y;
    e->info->pos.z = z;
    e->f32 = 0;
    e->f28 = e->info->pos.y;
    *(int *)&e->path[0] = 0;
    *(int *)&e->path[4] = 0;
    func_06036d28(e, 0);
    return e;
}
