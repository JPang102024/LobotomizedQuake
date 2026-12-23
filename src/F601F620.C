#include "ENT.H"
#include "PAD.H"
extern void func_0601358c();

/* something that is not seen for the first second, then moves (kind 32 or 33) */
void func_0601f620(ent_t *e, int msg, ent_t *who)
{
    int n;

    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == e)
            func_0601358c(e->info);
        break;
    case 0:
        n = e->f28 + 1;
        e->f28 = n;
        if (n >= 30) {
            if (n == 30)
                e->info->flags &= ~128;
            if (func_06014e10(e->info) & 0x4000)
                if (e->kind == 32)
                    n = 0;
        }
        break;
    }
}
