#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short *D_060b0a20;
extern void func_0603c110();

/* make the master of the arena */
ent_t *func_0603c880(parm_t *p)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_0603c110, 71, 1);

    e->info = (info_t *)func_060134a4(p->sect, 0x50000, 0x10000, 0, 0, 162, e);
    if (e->info == 0)
        return 0;
    func_06037850(e, p);
    e->info->f76 = 0;
    e->info->f80 = 0;
    e->info->s70 = D_060b0a20[22];
    e->info->f40 = 0;
    e->info->f32 = func_06013018(e->info->f32);
    S16(e, 24) = 0;
    e->f32 = 0;
    e->f28 = 0;
    S32(e, 40) = 0;
    S32(e, 36) = 0;
    S32(e, 44) = 0;
    S32(e, 48) = 0;
    S8(e, 76) = 1;
    S8(e, 77) = 0;
    e->f60 = e->f64 = 0;
    e->f72 = e->f68 = 0;
    func_0602a684(e, D_060b1540);
    return e;
}
