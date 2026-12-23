#include "ENT.H"
#include "SPAWN.H"
extern int D_0606494c;
extern ent_t *D_06074a2c;
extern int func_06036a34(), func_06014e10(), func_060368b8();
extern void func_060369d4(), func_060218dc(), func_0602b9f4(), func_0602a810(), func_0601358c(), func_06036d28(), func_06036c94();

/* spawn: waits, wakes when the player is near, bursts */
void func_0602800c(ent_t *me, int msg, ent_t *who, int dmg)
{
    ent_t *e = me;
    int r;

    switch (msg) {
    case 10:
        if (func_06036a34(e, who, dmg, -20)) {
            func_060369d4(e);
            func_060218dc(e);
            func_0602b9f4(e, e, e->info, e->info->sect, 100, 0, 0);
            func_0602a810(me);
        }
    case 11:
        if (who == me)
            func_0601358c(e->info);
        break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        break;
    case 0:
        r = func_06014e10(e->info);
        switch (S16(e, 24)) {
        case 0:
            if ((S16(e, 30) & 15) == (D_0606494c & 15) && func_060368b8(e->info, D_06074a2c->info) < 0xc80000) {
                e->f56 = 1;
                func_06036d28(e, 1);
                func_06036c94(e, 0);
            }
            break;
        case 1:
            if (r & 0x4000)
                func_06036d28(e, 2);
            break;
        case 2:
            if (++e->f56 == 50) {
                func_060369d4(e);
                func_060218dc(e);
                func_0602b9f4(e, e, e->info, e->info->sect, 100, 0, 0);
            }
            break;
        }
        break;
    }
}
