#include "ENT.H"
#include "PAD.H"
extern void func_0601358c(), func_0602a810();

/* pictures that rise for a while, then disappear */
void func_06029594(ent_t *e, int msg, ent_t *who)
{
    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == e)
            func_0601358c(e->info);
        break;
    case 0:
        func_06014e10(e->info);
        e->info->pos.y += 0x20000;
        e->f28 -= 0x20000;
        if (e->f28 <= 0)
            func_0602a810(e);
        break;
    }
}
