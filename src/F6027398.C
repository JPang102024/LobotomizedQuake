#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern int D_06063fe8[], D_0606494c;
extern ent_t *D_06074a2c;
extern short D_06063e06[];
extern int func_06013018(), func_06015310(), func_0600d9e8();
extern void func_0601e6c8(), func_06018288(), func_060182ec(), func_0602b9f4(), func_0603e790(), func_0601833c(), func_0601358c(), func_060375b0(), func_0603e818();

static __inline__ ent_t *glow(int sect, int x, int y, int z, int *curve, int speed)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_0601e6c8, 39, 1);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, 0, 167, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos.x = x;
    e->info->pos.y = y;
    e->info->pos.z = z;
    e->f20 = (int)D_06063e06;
    e->f28 = (int)curve;
    e->f32 = (ent_t *)speed;
    func_06018288(e->info, curve[0] >> 16, curve[4] >> 16, curve[8] >> 16);
    *(int *)&e->path[0] = 0;
    return e;
}

static __inline__ void puff(ent_t *e)
{
    vec_t v;

    v = e->info->pos;
    v.y -= e->info->radius >> 1;
    func_0602a810(e);
    func_0603e818(&v, e->info->sect);
}

/* things to pick up */
void func_06027398(ent_t *me, int msg, ent_t *who)
{
    ent_t *e = me;
    int k;

    switch (msg) {
    case 10:
        if (e->kind == 70 || e->kind == 74) {
            func_0602b9f4(e, 0, e->info, e->info->sect, 120, 0, 0);
            func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, 36, 80000, 0, 0);
            glow(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, D_06063fe8, 0x1000);
            func_0603e790(e->info, e->info->sect);
            func_0602a810(me);
        }
        break;
    case 11:
        if (who != me)
            break;
        if (S32(e, 44))
            func_0601833c(e->info);
        func_0601358c(e->info);
        break;
    case 21:
        if (who != D_06074a2c)
            break;
        if (!func_0600d9e8(me))
            break;
        switch (e->kind) {
        case 27:
            func_060375b0(12, 6001, 0);
            break;
        case 24:
            func_060375b0(12, 6000, 0);
            break;
        }
        func_0602a810(me);
        break;
    case 5:
        if (e->kind == 101 || e->kind == 102 || e->kind == 103 || e->kind == 104) {
            if (!S32(e, 44)) {
                func_06018288(e->info, 25, 31, 25);
                func_0602a664(e, D_060b1540);
            }
            S32(e, 44) = 15;
        }
        break;
    case 0:
        if (S32(e, 40) & 4)
            e->info->f76 = func_06013018(e->info->f76 + 0x30000);
        if (e->kind == 265) {
            if (func_06015310(e->info) & 0x20000) {
                e->info->vel.x = 0;
                e->info->vel.y = 0;
                e->info->vel.z = 0;
                e->info->flags |= 0x40000020;
            }
            if (S16(e, 48))
                S16(e, 48)--;
            else {
                puff(me);
            }
        } else if (e->kind == 101 || e->kind == 102 || e->kind == 103 || e->kind == 104) {
            if (S32(e, 44)) {
                k = 31 - abs(8 - ((D_0606494c >> 2) & 15));
                func_060182ec(e->info, k, 31, k);
                S32(e, 44)--;
            } else {
                func_0601833c(e->info);
                func_0602a664(e, D_060c2620);
            }
        }
        break;
    }
}
