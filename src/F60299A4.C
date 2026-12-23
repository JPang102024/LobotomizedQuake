#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern sector_t *D_060745b8;
extern int D_06074c80[], D_06064040[];
extern info_t *D_06074b74;
extern short D_06063e06[], D_060b1270[];
extern int func_06013018(), func_0601261c(), func_060154cc();
extern void func_0601e6c8(), func_06018288(), func_060375b0(), func_0602a7c4(), func_0600d0e0(), func_060153a8(), func_0601e044(), func_06013054(), func_0603e818();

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

/* teleporter */
void func_060299a4(ent_t *me, int msg, int who, ent_t *x)
{
    ent_t *e = me;
    vec_t v, w, d;

    switch (msg) {
    case 4:
        if (S16(e, 18))
            break;
        if (!S32(e, 40))
            break;
        if (S32(e, 24)) {
            S16(e, 18) = 3;
            func_0602a664(e, D_060b1540);
        } else
            func_060375b0(23, S32(e, 44), e);
        break;
    case 23:
        if (who != S32(e, 44))
            break;
        if (e == x)
            break;
        if (S32(e, 40))
            break;
        func_0602a7c4(x, 24, who, e);
        break;
    case 24:
        if (who != S32(e, 44))
            break;
        S32(e, 28) = S16(x, 16);
        S32(e, 32) = S32(x, 32);
        S16(e, 18) = 3;
        func_0602a664(e, D_060b1540);
        break;
    case 0:
        if (S16(e, 18) == 3 || D_06074b74->sect == S16(e, 16)) {
            S16(e, 18) = 2;
            if (S32(e, 24)) {
                func_0600d0e0(S32(e, 24));
                break;
            }
            if (!S32(e, 44))
                break;
            v.x = D_060745b8[S32(e, 28)].x << 16;
            v.y = D_060745b8[S32(e, 28)].y << 16;
            v.z = D_060745b8[S32(e, 28)].z << 16;
            v.y += D_06074b74->radius - func_0601261c(S32(e, 28), &v);
            func_060153a8(D_06074b74, S32(e, 28), &v);
            D_06074b74->f32 = -(S32(e, 32) << 16);
            D_06074c80[0] = func_06013018(D_06074b74->f32);
            func_0601e044(e, &v, D_060b1270[e->kind]);
            func_06013054(func_06013018(D_06074c80[0]), func_06013018(D_06074c80[1]), &d);
            w.x = D_06074b74->pos.x + (d.x << 5) + (d.x << 4);
            w.y = D_06074b74->pos.y + (d.y << 5) + (d.y << 4);
            w.z = D_06074b74->pos.z + (d.z << 5) + (d.z << 4);
            func_0603e818(&w, func_060154cc(&w, D_06074b74->sect));
            glow(func_060154cc(&w, D_06074b74->sect), w.x, w.y, w.z, D_06064040, 0x3000);
        } else if (S16(e, 18) == 2) {
            S16(e, 18) = 0;
            func_0602a664(e, D_060c2620);
        }
        break;
    }
}
