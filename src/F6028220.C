#include "ENT.H"
#include "PAD.H"
extern void func_0601358c(), func_0602a810();

/* pictures that play once, perhaps after a delay, then disappear */
void func_06028220(ent_t *e, int msg, ent_t *who)
{
    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == e)
            func_0601358c(e->info);
        break;
    case 0:
        if (e->f28) {
            if (--e->f28)
                break;
            e->info->flags &= ~128;
        }
        if (func_06014e10(e->info) & 0x4000)
            func_0602a810(e);
        break;
    }
}
