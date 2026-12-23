#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_06064032[];
extern ent_t *D_06074a2c;
extern void func_060283c0();

/* make such a blow above src, for "arg" harm */
ent_t *func_06028434(ent_t *src, int arg)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_060283c0, 65, 4);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(src->info->sect, 0x100000, 0x10000, 0, 0, 39, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos.x = src->info->pos.x;
    e->info->pos.y = src->info->pos.y + 0x400000;
    e->info->pos.z = src->info->pos.z;
    e->f20 = (int)D_06064032;
    *(ent_t **)&e->path[0] = src;
    e->f28 = (int)D_06074a2c;
    *(int *)&e->path[2] = arg;
    func_06036d28(e, 0);
    return e;
}
