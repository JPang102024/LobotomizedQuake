#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_06063ee6[];
extern int D_060b1490, D_060b14dc;
extern vec_t D_060b14a0, D_060b14b0, D_060b14c0, D_060b14d0, D_060b14e0, D_060b1530;
extern void func_06023440();

/* the final monster, with the three points around it and those above them */
ent_t *func_06023938(parm_t *p)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06023440, 251, 5);

    func_0602a684(e, D_060b1540);
    e->info = (info_t *)func_060134a4(p->sect, 0x300000, 0x10000, 0, 0, 0x2000c80, e);
    func_06037850(e, p);
    e->info->pos = p->pos;
    e->info->f32 = p->ang;
    e->info->f80 = 0;
    e->f20 = (int)D_06063ee6;
    func_06036d28(e, 0);
    S16(e, 28) = 3;
    S32(e, 32) = 0;
    S16(e, 30) = D_06064950++;
    e->info->s74 = 14;
    S16(e, 48) = 0;
    S8(e, 50) = S8(e, 51) = 1;
    S8(e, 52) = 1;
    S8(e, 53) = 1;
    D_060b14dc = D_060b1490 = 0;
    D_060b14a0 = e->info->pos;
    D_060b14a0.x += 300 << 16;
    D_060b14a0.y += -250 << 16;
    D_060b14a0.z += 50 << 16;
    D_060b14c0 = D_060b14a0;
    D_060b14c0.y += 350 << 16;
    D_060b14e0 = e->info->pos;
    D_060b14e0.x += -250 << 16;
    D_060b14e0.y += -250 << 16;
    D_060b14e0.z += 50 << 16;
    D_060b14d0 = D_060b14e0;
    D_060b14d0.y += 350 << 16;
    D_060b14b0 = e->info->pos;
    D_060b14b0.y += -250 << 16;
    D_060b14b0.z += 50 << 16;
    D_060b1530 = D_060b14b0;
    D_060b1530.y += 350 << 16;
    return e;
}
