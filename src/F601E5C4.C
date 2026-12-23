#include "ENT.H"
#include "PAD.H"
extern unsigned int D_06074c58;
extern void func_0601358c(), func_060364c0();

/* light that flickers: brighter and darker, all of them together */
void func_0601e5c4(ent_t *e, int msg, ent_t *who)
{
    int v;

    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == e)
            func_0601358c(e->info);
        break;
    case 0:
        v = D_06074c58 & 0x80000000;
        if (*(int *)&e->path[0] != v) {
            func_060364c0(e->info->sect, v ? 19 : 12);
            *(int *)&e->path[0] = v;
        }
        break;
    }
}
