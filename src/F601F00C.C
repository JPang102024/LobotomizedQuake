#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short *D_060b0a20;
extern int D_06063e0c;
extern void func_0601eef4();

/* throw one gib */
ent_t *func_0601f00c(int sect, vec_t *pos, int pic, int unused, int bleed)
{
    ent_t *e;

    if (D_06063e0c > 20)
        return 0;
    e = (ent_t *)func_0602a7a0(func_0601eef4, 20, 1);
    if (e == 0)
        return 0;
    D_060b0a20[20] = 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0xa000, 0, 0x2004007, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->f36 = 32000;
    e->info->pos = *pos;
    e->info->vel.x = (func_0604c584() & 0x7ffff) - 0x20000;
    e->info->vel.z = (func_0604c584() & 0x7ffff) - 0x20000;
    e->info->vel.y = (func_0604c584() & 0x1ffff) + 0x60000;
    e->info->f76 = 0;
    e->info->f80 = 0;
    e->info->s74 = 16;
    S16(e, 28) = pic;
    e->f20 = (int)&S16(e, 28);
    S32(e, 32) = func_0601312c() & 31;
    S16(e, 26) = bleed;
    func_06036d28(e, 0);
    D_06063e0c++;
    return e;
}
