#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_06063fcc[];
extern void func_06026a00();

/* make a shambler */
ent_t *func_06027060(parm_t *p)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06026a00, 242, 5);
    info_t *i;

    func_0602a684(e, D_060b1540);
    i = (info_t *)func_060134a4(p->sect, 0x260000, 0x10000, 0xa000, 0, 0x2000c00, e);
    e->info = i;
    if ((p->flags & 1) || (p->flags & 4)) {
        i->flags |= 167;
        func_0602a684(e, D_060c2620);
    }
    func_06037850(e, p);
    e->info->pos = p->pos;
    e->info->f32 = p->ang;
    e->info->f80 = 0;
    e->f20 = (int)D_06063fcc;
    func_06036d28(e, 0);
    S16(e, 28) = 600;
    e->f32 = 0;
    e->state = -1;
    S16(e, 30) = D_06064950++;
    S16(e, 72) = 0;
    e->f56 = 0;
    return e;
}
