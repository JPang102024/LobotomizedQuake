#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
extern hit_t D_06074cc0[];
extern int D_06074c50;
extern ent_t *D_06074a2c;
extern void func_0603695c(), func_0601358c(), func_0602a7c4();

/* bouncing bomb: goes off on touching someone, or after 2 seconds; 20 harm, 40 with Quad Damage */
void func_060210dc(ent_t *me, int msg, ent_t *who)
{
    ent_t *e = me;
    int r, n;

    switch (msg) {
    case 11:
        if (who == me)
            func_0601358c(me->info);
        break;
    case 5:
        func_0603695c(me);
        break;
    case 0:
        func_06014e10(me->info);
        r = func_06015310(me->info);
        if ((r & 0x80000) && D_06074cc0[r & 0xffff].ent != (ent_t *)me->f28) {
            n = 20;
            if (D_06074c50 && (ent_t *)me->f28 == D_06074a2c)
                n = 40;
            func_0602a7c4(D_06074cc0[r & 0xffff].ent, 10, n, e);
            func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, 40, 0x10000, 0xa11f, 0);
            func_0602a810(me);
        } else if (++S32(e, 32) > 59) {
            func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, 40, 0x10000, 0xa11f, 0);
            func_0602a810(me);
        }
        break;
    }
}
