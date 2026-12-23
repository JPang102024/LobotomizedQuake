#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern int D_06063e0c;
extern void func_0601358c(), func_0603e924();

/* gib */
void func_0601eef4(ent_t *me, int msg, ent_t *who)
{
    ent_t *e = me, *g;

    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == me) {
            func_0601358c(me->info);
            D_06063e0c--;
        }
        break;
    case 0:
        if (!(me->info->flags & 32))
            me->info->f80 = func_06013018(me->info->f80 + 0x50000);
        if (func_06015310(me->info) & 0x20000) {
            me->info->vel.y >>= 1;
            if (me->info->vel.y <= 0x3fff)
                me->info->flags |= 32;
        }
        g = e;
        if ((!(g->info->flags & 32) && (func_0601312c() & 3) == 3) || ((S16(g, 26) & 1) && (func_0601312c() & 3) == 3))
            func_0603e924(g->info, g->info->sect);
        S32(g, 32)++;
        if (S32(g, 32) > 90)
            g->info->f36 = 32000 - (S32(g, 32) - 90) * 2048;
        if (S32(g, 32) > 150)
            func_0602a810(me);
        break;
    }
}
