#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_06063ee0[];
extern void func_0602303c();

/* make Shub-Niggurath */
ent_t *func_06023340(parm_t *p)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_0602303c, 252, 5);

    func_0602a684(e, D_060b1540);
    e->info = (info_t *)func_060134a4(p->sect, 0x460000, 0x10000, 0xa000, 0, 0x2000020, e);
    func_06037850(e, p);
    e->info->pos = p->pos;
    e->info->f32 = func_06013018(p->ang + 0xb40000);
    e->info->f76 = e->info->f32;
    e->info->f80 = 0;
    e->f20 = (int)D_06063ee0;
    func_06036d28(e, 0);
    S16(e, 28) = 60;
    e->f32 = 0;
    e->state = -1;
    S16(e, 30) = D_06064950++;
    e->f56 = 0;
    e->info->s74 = 14;
    e->f64 = 0;
    e->f68 = 0;
    return e;
}
