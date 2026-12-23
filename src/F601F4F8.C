#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short *D_060b0a20;
extern void func_0601f474();

/* make such a piece; up = throw it higher */
ent_t *func_0601f4f8(int sect, vec_t *pos, int pic, int up, int frame)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_0601f474, 86, 1);

    if (e == 0)
        return 0;
    D_060b0a20[86] = 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0xa000, 0, 7, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->f36 = 32000;
    e->info->pos = *pos;
    e->info->vel.x = (func_0604c584() & 0x7ffff) - 0x40000;
    e->info->vel.z = (func_0604c584() & 0x7ffff) - 0x40000;
    if (up)
        e->info->vel.y = (func_0604c584() & 0x3ffff) + 0x80000;
    else
        e->info->vel.y = func_0604c584() & 0xfffff;
    S16(e, 28) = pic;
    e->f20 = (int)&S16(e, 28);
    e->f32 = 0;
    func_06036d28(e, 0);
    e->info->f40 = frame;
    return e;
}
