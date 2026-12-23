#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short *D_060b0a20;
extern int D_06063e10;
extern void func_0601f2c4();

/* make a piece of a box, 11 at most at one time */
ent_t *func_0601f34c(int sect, vec_t *pos, int pic, int frame, int arg)
{
    ent_t *e;

    if (D_06063e10 > 10)
        return 0;
    e = (ent_t *)func_0602a7a0(func_0601f2c4, 21, 1);
    if (e == 0)
        return 0;
    D_060b0a20[21] = 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0xa000, 0, 0x4007, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->f36 = 32000;
    e->info->pos = *pos;
    e->info->vel.x = (func_0604c584() & 0xfffff) - 0x80000;
    e->info->vel.z = (func_0604c584() & 0xfffff) - 0x80000;
    e->info->vel.y = (func_0604c584() & 0x7ffff) + 0x80000;
    S16(e, 28) = pic;
    e->f20 = (int)&S16(e, 28);
    e->f32 = 0;
    S32(e, 36) = arg;
    func_06036d28(e, 0);
    e->info->f40 = frame;
    D_06063e10++;
    return e;
}
