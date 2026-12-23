#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_06063fe4[], *D_060b0a20;
extern int func_06013018();
extern void func_06027398();

/* something to pick up */
ent_t *func_060277a4(parm_t *p, int kind)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06027398, kind, 1);
    int size, flags;

    if (!e)
        return 0;
    switch (kind) {
    case 28:
    case 46:
        size = 0x80000;
        break;
    case 11:
    case 48:
        size = 0xa0000;
        break;
    case 29:
    case 44:
    case 47:
        size = 0xc0000;
        break;
    case 0:
    case 1:
    case 3:
    case 4:
    case 6:
    case 8:
    case 94:
        size = 0xf0000;
        break;
    case 74:
        size = 0x120000;
        break;
    case 125:
    case 126:
    case 127:
    case 128:
    case 129:
    case 130:
    case 131:
    case 132:
    case 133:
    case 134:
    case 135:
    case 136:
    case 137:
    case 138:
    case 139:
    case 140:
    case 141:
    case 142:
    case 143:
    case 144:
    case 145:
        size = 0x10000;
        break;
    default:
        size = 0x100000;
        break;
    }
    switch (kind) {
    case 265:
        flags = 2;
        S16(e, 48) = 3600;
        break;
    case 70:
    case 74:
        flags = 32;
        break;
    default:
        flags = 0x40000022;
        break;
    }
    e->info = (info_t *)func_060134a4(p->sect, size, 0x10000, 0, D_060b0a20[kind], flags | 0x2000000, e);
    func_06037850(e, p);
    e->info->f76 = func_06013018(-e->info->f32);
    if (!e->info)
        return 0;
    e->f20 = (int)D_06063fe4;
    e->info->pos = p->pos;
    e->f32 = 0;
    e->f28 = e->info->pos.y;
    S32(e, 36) = 0;
    S32(e, 44) = 0;
    e->info->s74 = -0x4211;
    switch (kind) {
    case 0: case 1: case 3: case 4: case 6: case 8: case 10: case 24: case 27: case 69: case 88:
    case 93: case 94: case 98: case 99: case 101: case 102: case 103: case 104:
        S32(e, 40) |= 4;
        func_06036d28(e, 0);
        break;
    case 265:
        e->info->vel.x = (func_0604c584() & 0x7ffff) - 0x40000;
        e->info->vel.z = (func_0604c584() & 0x7ffff) - 0x40000;
        e->info->vel.y = (func_0604c584() & 0x3ffff) + 0x40000;
        e->info->f52 = 0xa000;
        S32(e, 40) |= 4;
        func_06036d28(e, 0);
        break;
    case 131:
        e->info->s70 = D_060b0a20[e->kind] + 1;
        e->info->f40 = 0;
        S32(e, 40) = 0;
        break;
    default:
        S32(e, 40) = 0;
        func_06036d28(e, 0);
        break;
    }
    e->info->f76 = 0;
    e->info->f76 = func_06013018(-e->info->f32);
    e->info->f80 = 0;
    if (S32(e, 40) & 4)
        func_0602a684(e, D_060b1540);
    else
        func_0602a684(e, D_060c2620);
    e->info->s74 = 16;
    return e;
}
