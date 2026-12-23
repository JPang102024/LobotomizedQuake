#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
typedef struct { char pad[36]; int *ref; } wall_t;   /* 40 bytes */
typedef struct { char pad[56]; ent_t *ent; int flags; char pad2[20]; } hit_t;
extern wall_t *D_0607459c;
extern hit_t D_06074cc0[];
extern ent_t *D_06074a2c;
extern int D_06074c50, D_06074a40[], D_06064bbc, D_06074c80[], D_06064bc0[];
extern int func_06013018(), func_06015310(), func_0601e41c(), func_060154cc();
extern void func_06038f90(), func_0602a7c4(), func_0602b9f4(), func_0603e790(), func_0601833c(), func_0601358c(), func_0601e044(), func_06013054();

/* sector that shakes now and then */
ent_t *func_0603902c(int sect)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06038f90, 53, 3);

    func_0602a684(e, D_060b1540);
    func_0602a8c0(sect, e);
    S16(e, 16) = sect;
    S32(e, 20) = 0;
    S32(e, 24) = 0;
    S32(e, 32) = 0;
    S16(e, 18) = 0;
    S32(e, 28) = 0;
    return e;
}

/* grenade in flight */
void func_060390a0(ent_t *me, int msg, ent_t *who)
{
    ent_t *e = me;
    vec_t v, d, w;
    int r, dmg, range, small, ang, i, p;
    ent_t *t;

    switch (msg) {
    case 11:
        if (who != e)
            break;
        if (e->info->f36 == 48000)
            func_0601833c(e->info);
        func_0601358c(e->info);
        break;
    case 0:
        r = func_06015310(e->info);
        t = 0;
        if (!r)
            goto timer;
        small = 0;
        if (func_0601e41c(r)) {
            func_0602a810(e);
            break;
        }
        if ((r & 0x80000) && D_06074cc0[r & 0xffff].ent == (ent_t *)e->f28)
            goto timer;
        if (r & 0x80000)
            t = D_06074cc0[r & 0xffff].ent;
        if ((r & 0x40000) && (ent_t *)e->f28 == D_06074a2c && D_0607459c[r & 0xffff].ref)
            func_0602a7c4(D_0607459c[r & 0xffff].ref, 2, e->info, 0);
        range = 120;
        dmg = func_0601312c() / 65535.0 * 20.0 + 100.0;
        if ((ent_t *)e->f28 == D_06074a2c && D_06074c50) {
            dmg <<= 2;
            range <<= 2;
            small = 1;
        }
        if ((D_06074a40[7] & 128) && (ent_t *)e->f28 == D_06074a2c) {
            v = e->info->pos;
            v.x -= e->info->vel.x * 2;
            v.y -= e->info->vel.y * 2;
            v.z -= e->info->vel.z * 2;
            D_06064bbc++;
            func_06013054(func_06013018(D_06074c80[0]), 0x550000, &d);
            w.x = d.x * 3;
            w.y = d.y * 3;
            w.z = d.z * 3;
            w.y += 0x60000;
            func_06039b40(func_060154cc(&v, e->info->sect), &v, &w, -D_06074c80[0], -D_06074c80[1], D_06074a2c, 43, 120);
            ang = D_06074c80[0] + (-45 << 16);
            for (i = 0; i < 4; i++) {
                if (!D_06074a40[13])
                    break;
                D_06064bbc++;
                D_06074a40[13]--;
                D_06074a40[14]--;
                p = (func_0601312c() & 31) << 16;
                func_06013054(func_06013018(ang), p, &d);
                w.x = d.x * 3;
                w.y = d.y * 3;
                w.z = d.z * 3;
                w.y += 0x60000;
                func_06039b40(func_060154cc(&v, e->info->sect), &v, &w, -D_06074c80[0], -D_06074c80[1], D_06074a2c, 43, 120);
                ang += 90 << 16;
            }
            func_0603e790(e->info, e->info->sect);
            func_0601e044(e, e->info, D_060b0a40[1] + 19);
        } else {
            if (t) {
                if (*(int *)t == 0xf20005)
                    dmg /= 2;
                func_0602a7c4(t, 10, dmg, e);
            }
            func_0602b9f4(e, e->f28, e->info, e->info->sect, range, t, small);
            func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, 36, 80000, 0, 0);
            range = 0x1000;
            func_0601e784(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, D_06064bc0, range);
            func_0603e790(e->info, e->info->sect);
        }
        func_0602a810(me);
        break;
    timer:
        if (!S32(e, 32))
            func_0602a810(me);
        else {
            S32(e, 32)--;
            if (S32(e, 32) & 4)
                func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, 40, 10000, 0, 0);
        }
        break;
    case 5:
        break;
    }
}
