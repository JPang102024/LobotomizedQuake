#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_06063e7c[], *D_060b0a20;
extern void func_060219ac();

/* make a thrown thing (kind 43) that func_060219ac runs */
ent_t *func_06021be0(int sect, vec_t *pos, vec_t *vel, int arg)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_060219ac, 43, 4);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x40000, 0x10000, 0x14000, D_060b0a20[43], 7, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->f36 = 15000;
    e->info->pos = *pos;
    e->info->vel = *vel;
    e->f20 = (int)D_06063e7c;
    func_06036d28(e, 0);
    e->f28 = arg;
    return e;
}
