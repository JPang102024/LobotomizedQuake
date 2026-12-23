#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_06063e2a[];
extern void func_06020708();

/* make a scrag */
ent_t *func_06020e00(parm_t *p)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06020708, 37, 5);
    info_t *i;

    func_0602a684(e, D_060c2620);
    i = (info_t *)func_060134a4(p->sect, 0x230000, 0xf333, 0, 0, 0x2000000, e);
    e->info = i;
    if ((p->flags & 1) || (p->flags & 4))
        i->flags |= 167;


    func_06037850(e, p);
    e->info->pos = p->pos;
    e->info->f32 = p->ang;
    e->info->f80 = 0;
    e->info->f36 = 65000;
    e->f20 = (int)D_06063e2a;
    func_06036d28(e, 0);
    S16(e, 28) = 80;
    e->f32 = 0;
    e->state = -1;
    S16(e, 30) = D_06064950++;
    S16(e, 60) = 0;
    e->f56 = 0;
    S8(e, 64) = 0;
    return e;
}
