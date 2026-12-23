#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_06063e16[];
extern void func_0601f754();

/* make a rotfish */
ent_t *func_0601fd00(parm_t *p)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_0601f754, 23, 5);
    info_t *i;

    func_0602a684(e, D_060c2620);
    i = (info_t *)func_060134a4(p->sect, 0x140000, 0x10000, 0, 0, 0x2000200, e);
    e->info = i;
    if ((p->flags & 1) || (p->flags & 4))
        i->flags |= 167;
    func_06037850(e, p);
    e->info->pos = p->pos;
    e->info->f32 = p->ang;
    e->info->f80 = 0;
    e->info->f36 = 40000;
    e->f20 = (int)D_06063e16;
    func_06036d28(e, 0);
    S16(e, 28) = 25;
    e->state = -1;
    e->f32 = 0;
    S16(e, 30) = D_06064950++;
    e->info->s74 = 14;
    S8(e, 58) = 0;
    return e;
}
