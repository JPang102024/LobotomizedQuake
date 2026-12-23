#include "ENT.H"
#include "PAD.H"
extern int D_06063e10;
extern void func_0601358c(), func_0602a810();

/* piece of a box: bounces five times, then disappears */
void func_0601f2c4(ent_t *e, int msg, ent_t *who)
{
    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == e) {
            func_0601358c(e->info);
            D_06063e10--;
        }
        break;
    case 0:
        if (func_06015310(e->info) & 0x20000) {
            e->info->vel.x >>= 1;
            e->info->vel.y >>= 1;
            e->info->vel.z >>= 1;
            if (++*(int *)&e->f32 > 5)
                func_0602a810(e);
        }
        break;
    }
}
