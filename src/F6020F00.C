#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
extern hit_t D_06074cc0[];
extern void func_0603695c(), func_0601833c(), func_0601358c(), func_0602a7c4(), func_060182ec();

/* shot that does 20 harm and gives a yellow light */
void func_06020f00(ent_t *e, int msg, ent_t *who)
{
    ent_t *me = e;
    int r, k;

    switch (msg) {
    case 11:
        if (who == e) {
            func_0601833c(e->info);
            func_0601358c(e->info);
        }
        break;
    case 5:
        func_0603695c(e);
        break;
    case 0:
        r = func_06014e10(e->info);
        if (S16(e, 24) == 0) {
            r = func_06015310(e->info);
            if ((r & 0x80000) && D_06074cc0[r & 0xffff].ent != (ent_t *)e->f28) {
                func_0602a7c4(D_06074cc0[r & 0xffff].ent, 10, 20, e);
                func_06036d28(e, 1);
                func_060182ec(e->info, 5, 5, 0);
            }
            if (r & 0x70000)
                func_06036d28(me, 1);
        } else {
            k = e->info->f40 * 2;
            func_060182ec(e->info, k + 5, k + 5, k);
            if (r & 0x4000)
                func_0602a810(e);
        }
        break;
    }
}
