#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_06063e14[];
extern void func_0601f620();

/* make such a thing */
ent_t *func_0601f68c(int sect, int x, int y, int z, int size)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_0601f620, size, 1);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, 0, 167, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos.x = x;
    e->info->pos.y = y;
    e->info->pos.z = z;
    e->f32 = (ent_t *)(func_0601312c() & 64);
    if (e->f32)
        e->info->f36 = 0xbb80;
    else
        e->info->f36 = 0x6d60;
    e->f20 = (int)D_06063e14;
    e->f28 = 0;
    func_06036d28(e, 0);
    return e;
}
