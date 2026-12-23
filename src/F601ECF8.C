#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_06063e0a[];
extern ent_t *func_0602a7a0();
extern info_t *func_060134a4();
extern int func_06013018();
extern void func_0601e9c4(), func_06018288();

/* flying shot, with its light if it has one */
ent_t *func_0601ecf8(int sect, vec_t *pos, vec_t *vel, int owner, int yaw, int pitch, int kind, int dmg, int type,
                     char r, char g, char b)
{
    ent_t *e = func_0602a7a0(func_0601e9c4, kind, 4);

    if (!e)
        return 0;
    e->info = func_060134a4(sect, 0x80000, 0x10000, 0, 0, 0x2000007, e);
    if (!e->info)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos = *pos;
    e->info->vel = *vel;
    e->info->f32 = func_06013018(yaw);
    e->info->f76 = func_06013018(yaw);
    e->info->f80 = func_06013018(pitch - 0xa0000);
    e->info->s74 = 14;
    e->f20 = (int)D_06063e0a;
    func_06036d28(e, 0);
    e->f28 = owner;
    S16(e, 36) = dmg;
    S16(e, 38) = type;
    if (r || g || b) {
        func_06018288(e->info, 16 - r, 16 - g, 16 - b);
        S8(e, 40) = 1;
    } else
        S8(e, 40) = 0;
    S32(e, 44) = 10;
    switch (e->kind) {
    case 18:
        if (type == 32) {
            func_06018288(e->info, 24, 26, 31);
            S8(e, 40) = 2;
        }
        e->info->f80 = func_06013018(pitch + 0xa0000);
        e->info->pos.y -= 0xa0000;
        break;
    case 77:
        func_06018288(e->info, 25, 30, 30);
        e->info->f80 = func_06013018(pitch + 0xa0000);
        e->info->pos.y -= 0xa0000;
        break;
    case 75:
        func_06018288(e->info, 20, 18, 31);
        e->info->f80 = func_06013018(pitch + 0xa0000);
        e->info->pos.y -= 0xa0000;
        break;
    case 14:
        func_06018288(e->info, 25, 30, 30);
        e->info->f80 = func_06013018(pitch);
        e->info->pos.y -= 0xa0000;
        break;
    }
    return e;
}
