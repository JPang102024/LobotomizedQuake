#include "ENT.H"
#include "PAD.H"
extern int D_0606494c;
extern void func_0601358c();

/* pictures that change slowly, for ever */
void func_06027bac(ent_t *e, int msg, ent_t *who)
{
    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == e)
            func_0601358c(e->info);
        break;
    case 0:
        if ((D_0606494c & 15) == 15)
            func_06014e10(e->info);
        break;
    }
}
