#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
typedef struct { unsigned short v[4]; short sect, flags, pad[7], nx, ny, nz; int d; int *obj; } wall_t;   /* 40 bytes */
extern sector_t *D_060745b8;
extern wall_t *D_0607459c;
extern int D_06074a40[];
extern short D_06063fe4[];
extern int func_06013018(), func_0601282c(), func_0601261c();
extern void func_06027398(), func_06029d6c();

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

/* secret place that holds an item until the player has it */
ent_t *func_0602a07c(void)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06029d6c, 165, 2);
    vec_t v;
    int i, sect, kind, h;

    func_0602a684(e, D_060c2620);
    S32(e, 36) = func_0602a944();
    for (i = D_060745b8[S32(e, 36)].first; i <= D_060745b8[S32(e, 36)].last; i++)
        if (D_0607459c[i].ny > 0)
            D_0607459c[i].obj = (int *)e;
    func_0602a944();
    S32(e, 44) = sect = func_0602a944();
    S32(e, 32) = kind = func_0602a944();
    S16(e, 20) = D_06064950++;
    S16(e, 18) = 0;
    S16(e, 16) = sect;
    v.x = D_060745b8[sect].x << 16;
    v.y = D_060745b8[sect].y << 16;
    v.z = D_060745b8[sect].z << 16;
    h = func_0601261c(sect, &v);
    v.y += 0x200000;
    v.y -= h;
    S32(e, 48) = v.x;
    S32(e, 52) = v.y;
    S32(e, 56) = v.z;
    S32(e, 24) = 0;
    S32(e, 28) = -128;
    S32(e, 40) = func_0601282c(v.x - (D_060745b8[S32(e, 36)].x << 16), v.z - (D_060745b8[S32(e, 36)].z << 16));
    S32(e, 40) = func_06013018(S32(e, 40) - 0x5a0000);
    if (!((D_06074a40[0] >> kind) & 1)) {
        S32(e, 24) = (int)item(sect, v.x, v.y, v.z, kind + 7);
        S16(e, 18) = 2;
        func_0602a684(e, D_060b1540);
    }
    return e;
}
