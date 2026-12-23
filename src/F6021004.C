#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_06063e3c[], *D_060b0a20;
extern void func_06020f00(), func_06018288();

/* make such a shot */
ent_t *func_06021004(int sect, vec_t *pos, vec_t *vel, int arg, int ang)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06020f00, 18, 4);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, D_060b0a20[18], 7, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos = *pos;
    e->info->vel = *vel;
    e->info->f32 = ang;
    e->f20 = (int)D_06063e3c;
    func_06036d28(e, 0);
    e->f28 = arg;
    func_06018288(e->info, 16, 16, 0);
    return e;
}
