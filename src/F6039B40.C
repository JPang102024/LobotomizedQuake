#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_06064bb8[];
extern void func_0603983c();

/* throw a grenade (kind 43), or a zombie's piece of meat (kind 73); arg = the harm it does */
ent_t *func_06039b40(int sect, vec_t *pos, vec_t *vel, int ang, int pitch, int owner, int kind, int arg)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_0603983c, kind, 4);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x50000, 0x10000, 0xa000, 0, 0x2004007, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->f36 = 16000;
    e->info->pos = *pos;
    e->info->vel = *vel;
    S32(e, 44) = arg;
    e->info->s74 = 14;
    e->f20 = (int)D_06064bb8;
    func_06036d28(e, 0);
    e->f28 = owner;
    e->f32 = (ent_t *)75;
    e->info->f76 = func_06013018(ang);
    e->info->f80 = pitch + 0x5a0000;
    if (e->info->f80 > 0xb40000)
        e->info->f80 -= 0x1680000;
    S32(e, 36) = 0;
    S32(e, 40) = 0x50000;
    if (e->kind == 73)
        e->info->f52 = 0x1400;
    return e;
}
