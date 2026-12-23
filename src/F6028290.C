#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_06064030[], *D_060b0a20;
extern void func_06028220();

/* one-shot sprite effect */
ent_t *func_06028290(sect, x, y, z, kind, speed, col, arg)
int sect, x, y, z, kind, speed;
unsigned short col;
int arg;
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06028220, kind, 1);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, D_060b0a20[kind], 167, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    if (col) {
        e->info->s74 = col;
        e->info->flags |= 0x80000;
    }
    e->info->pos.x = x;
    e->info->pos.y = y;
    e->info->pos.z = z;
    e->info->f36 = speed;
    e->f20 = (int)D_06064030;
    e->f28 = arg + 1;
    func_06036d28(e, 0);
    switch (e->kind) {
    case 40:
        e->info->flags |= 0x10000000;
        if (func_0601312c() & 1)
            e->info->flags |= 0x4000000;
        if (func_0601312c() & 1)
            e->info->flags |= 0x8000000;
    }
    return e;
}
