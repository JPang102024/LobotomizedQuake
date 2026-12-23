#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern sector_t *D_060745b8;
extern int D_06074a40[], D_06074c80[];
extern info_t *D_06074b74;
extern short D_06063fe4[];
extern int func_06013018();
extern void func_06027398(), func_0600acf8(), func_06008ef0(), func_06018288(), func_060182ec(), func_0601833c(), func_060375b0();
#define RGB(r, g, b) (((b) << 10) | (short)(((g) << 5) | 0x8000) | (r))

static __inline__ ent_t *item(int sect, int x, int y, int z, int size)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06027398, size, 1);

    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, 0, 39, e);
    func_0602a684(e, D_060b1540);
    e->f20 = (int)D_06063fe4;
    e->info->pos.x = x;
    e->info->pos.y = y;
    e->info->pos.z = z;
    e->f32 = 0;
    e->f28 = e->info->pos.y;
    *(int *)&e->path[0] = 0;
    *(int *)&e->path[4] = 0;
    e->info->s74 = -0x4211;
    func_06036d28(e, 0);
    *(int *)&e->path[2] = 1;
    e->info->flags |= 0x80000;
    return e;
}

/* secret place: draws the player to its middle, then the item fades in */
void func_06029d6c(ent_t *e, int msg, int who)
{
    int n, k;

    switch (msg) {
    case 11:
        if (who == S32(e, 24))
            S32(e, 24) = 0;
        break;
    case 4:
        if (S32(e, 24))
            break;
        if (S16(e, 18))
            break;
        func_0602a664(e, D_060b1540);
        S16(e, 18) = 3;
        func_0600acf8(0);
        S32(e, 28) = 0;
        break;
    case 0:
        switch (S16(e, 18)) {
        case 3:
            D_06074b74->vel.x += ((D_060745b8[S32(e, 36)].x << 16) - D_06074b74->pos.x) >> 5;
            D_06074b74->vel.z += ((D_060745b8[S32(e, 36)].z << 16) - D_06074b74->pos.z) >> 5;
            D_06074b74->vel.x -= D_06074b74->vel.x >> 3;
            D_06074b74->vel.z -= D_06074b74->vel.z >> 3;
            D_06074c80[0] = func_06013018(D_06074c80[0] + ((S32(e, 40) - D_06074c80[0]) >> 3));
            D_06074c80[2] = 0;
            D_06074c80[1] -= D_06074c80[1] >> 3;
            if (S32(e, 28)++ > 29) {
                S16(e, 18) = 1;
                S32(e, 28) = -32;
                D_06074a40[0] &= ~(1 << S32(e, 32));
                S32(e, 24) = (int)item(S32(e, 44), S32(e, 48), S32(e, 52), S32(e, 56), S32(e, 32) + 7);
                ((ent_t *)S32(e, 24))->info->flags |= 0x80080;
                *(unsigned short *)&((ent_t *)S32(e, 24))->info->s74 = 0xffff;
            }
            break;
        case 1:
            if (++S32(e, 28) == -16) {
                func_06008ef0(255, 255, 255, 7);
                func_06018288(((ent_t *)S32(e, 24))->info, 0, 0, 0);
                ((ent_t *)S32(e, 24))->info->flags &= ~0x81 | 1;
            }
            n = S32(e, 28);
            if (n >= 0) {
                func_060182ec(((ent_t *)S32(e, 24))->info, n, n, n);
                k = 31 - (n >> 1);
                ((ent_t *)S32(e, 24))->info->s74 = RGB(k, k, k);
                if (S32(e, 28) == 32) {
                    func_0602a664(e, D_060c2620);
                    S16(e, 18) = 0;
                    func_0600acf8(1);
                    func_0601833c(((ent_t *)S32(e, 24))->info);
                    func_060375b0(12, S32(e, 32) + 11000, 0);
                }
            }
            break;
        case 2:
            func_0602a664(e, D_060c2620);
            S16(e, 18) = 0;
            func_060375b0(12, S32(e, 32) + 11000, 0);
            break;
        }
        break;
    }
}
