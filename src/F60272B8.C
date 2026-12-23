#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_06063fe2[], *D_060b0a20;
extern void func_06027260();

/* make those, turned round at random */
ent_t *func_060272b8(int sect, int x, int y, int z, int size)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06027260, size, 1);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, D_060b0a20[19], 39, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos.x = x;
    e->info->pos.y = y;
    e->info->pos.z = z;
    e->f20 = (int)D_06063fe2;
    func_06036d28(e, 0);
    if (func_0601312c() & 1)
        e->info->flags |= 0x4000000;
    if (func_0601312c() & 1)
        e->info->flags |= 0x8000000;
    return e;
}
