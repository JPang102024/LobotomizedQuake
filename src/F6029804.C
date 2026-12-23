#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
typedef struct { char pad[84]; } wall_t;
extern wall_t D_06074cc0[], *D_06074b74;
extern short D_060b1270[];
extern int D_06074a40[], D_06063e00;
extern void func_0601358c(), func_0601df28(), func_0600d0e0();

/* the way out of a level: when the player touches it, go to level e + 26 */
void func_06029804(ent_t *me, int msg, ent_t *who)
{
    ent_t *e = me;
    int r;

    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == me)
            func_0601358c(me->info);
        break;
    case 0:
        if (S16(e, 28)) {
            if (--S16(e, 28) == 0)
                e->info->flags |= 7;
            break;
        }
        r = func_06015310(e->info);
        func_06014e10(e->info);
        if ((r & 0x80000) && &D_06074cc0[r & 0xffff] == D_06074b74) {
            func_0601df28(e, D_060b1270[68]);
            D_06074a40[7] &= ~0x800;
            D_06063e00 = 0;
            func_0600d0e0(S16(e, 26));
            S16(e, 28) = 60;
            e->info->flags &= ~7;
        }
        break;
    }
}
