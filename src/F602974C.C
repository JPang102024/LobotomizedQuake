#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_0606403a[];
extern void D_060296c8();

/* make such a bit */
ent_t *func_0602974c(int sect, vec_t *pos, vec_t *vel)
{
    ent_t *e = (ent_t *)func_0602a7a0(D_060296c8, 79, 1);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x10000, 0x10000, -0xa000, 0, 7, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos = *pos;
    e->info->vel = *vel;
    e->info->f36 = 0xfa00;
    e->f20 = (int)D_0606403a;
    func_06036d28(e, 0);
    return e;
}
