#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
extern hit_t D_06074cc0[];
extern int D_06064bbc, D_06074c50, D_06064bf0[];
extern ent_t *D_06074a2c;
extern int func_06013018();
extern void func_0601358c(), func_0601e044(), func_0602b9f4(), func_0603e790(), func_06036c94(), func_0602a7c4(), func_0603e924();

static __inline__ int jit(int v, int n, int bit)
{
    int d = n & 15;

    d <<= 16;
    if (!(n & bit))
        v -= d;
    else
        v += d;
    return v;
}

/* thrown grenade: bounces and goes off */
void func_0603983c(ent_t *me, int msg, ent_t *who)
{
    ent_t *e = me;
    int r, small, n, dmg;

    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == e) {
            func_0601358c(e->info);
            if (D_06064bbc && (ent_t *)e->f28 == D_06074a2c)
                D_06064bbc--;
        }
        break;
    case 0:
        e->info->f80 = func_06013018(e->info->f80 + S32(e, 40));
        e->info->f76 = func_06013018(e->info->f76 + S32(e, 36));
        if (S32(e, 32))
            S32(e, 32)--;
        r = func_06015310(e->info);
        if (e->kind == 43) {
            small = 0;
            if (r) {
                if (func_0601e41c(r)) {
                    func_0602a810(e);
                    break;
                }
                if (func_060128ac(e->info->vel.x, e->info->vel.y, e->info->vel.z) > 0xa0000)
                    func_0601e044(e, e->info, D_060b0a40[1] + 19);
                else {
                    S32(e, 40) = 0;
                    e->info->f80 = 0x5a0000;
                }
                if (S32(e, 40)) {
                    n = func_0601312c();
                    S32(e, 40) = jit(S32(e, 40), n, 1);
                    S32(e, 36) = jit(S32(e, 36), n, 2);
                }
                e->info->vel.x -= e->info->vel.x >> 3;
                e->info->vel.y -= e->info->vel.y >> 2;
                e->info->vel.z -= e->info->vel.z >> 3;
                if (((r & 0x80000) && D_06074cc0[r & 0xffff].ent != (ent_t *)e->f28) || !S32(e, 32)) {
                    dmg = S32(e, 44);
                    if ((ent_t *)e->f28 == D_06074a2c && D_06074c50) {
                        dmg <<= 2;
                        small = 1;
                    }
                    func_0602b9f4(e, e->f28, e->info, e->info->sect, dmg, 0, small);
                    func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, 36, 80000, 0, 0);
                    func_0601e784(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, D_06064bf0, 0x800);
                    func_0603e790(e->info, e->info->sect);
                    func_0602a810(me);
                    break;
                }
            }
            if (S32(e, 32) & 4)
                func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, 40, 10000, 0, 0);
        } else if (e->kind == 73) {
            if (r) {
                if ((r & 0x80000) && D_06074cc0[r & 0xffff].ent != (ent_t *)e->f28) {
                    func_06036c94(e, 0);
                    func_0602a7c4(D_06074cc0[r & 0xffff].ent, 10, S32(e, 44), e->f28);
                } else
                    func_06036c94(e, 1);
                func_0602a810(me);
            }
            if ((func_0601312c() & 3) == 3)
                func_0603e924(e->info, e->info->sect);
        }
        break;
    }
}
