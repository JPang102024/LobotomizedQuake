#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_06063e40[], *D_060b0a20;
extern int D_06074c50;
extern ent_t *D_06074a2c;
extern void func_060210dc();

/* make such a bomb */
ent_t *func_060211e0(int sect, vec_t *pos, vec_t *vel, int arg)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_060210dc, 41, 4);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0x14000, D_060b0a20[41], 0x4007, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos = *pos;
    e->info->vel = *vel;
    if (D_06074c50 && (ent_t *)arg == D_06074a2c)
        e->info->f36 = 80000;
    e->f20 = (int)D_06063e40;
    func_06036d28(e, 0);
    e->f28 = arg;
    e->f32 = (ent_t *)(func_0601312c() & 15);
    return e;
}
