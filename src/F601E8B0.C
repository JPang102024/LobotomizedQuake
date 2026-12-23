#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_06063e08[];
extern void func_0601e844();

/* make such a shot */
ent_t *func_0601e8b0(int sect, vec_t *pos, int unused, int ang, int pitch, int kind)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_0601e844, kind, 4);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x10000, 0x10000, 0, 0, 0x2000007, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos = *pos;
    e->info->pos.y -= 0x70000;
    e->info->vel.x = 0;
    e->info->vel.y = 0;
    e->info->vel.z = 0;
    e->info->f32 = func_06013018(ang);
    e->info->f76 = func_06013018(ang);
    e->info->f80 = func_06013018(pitch + 0xb40000);
    e->info->s74 = 14;
    e->f20 = (int)D_06063e08;
    func_06036d28(e, 0);
    e->f28 = 0;
    *(int *)((char *)e + 48) = 20;
    switch (e->kind) {
    case 84:
        break;
    case 85:
        e->info->f80 = func_06013018(pitch - 0x5a0000);
        break;
    }
    return e;
}
