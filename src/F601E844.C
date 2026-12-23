#include "ENT.H"
#include "PAD.H"
extern void func_0601358c(), func_0602a810();

/* shot that stays for as long as its pictures last, or until it touches something */
void func_0601e844(ent_t *e, int msg, ent_t *who)
{
    int a, b;

    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == e)
            func_0601358c(e->info);
        break;
    case 0:
        a = func_06015310(e->info);
        b = func_06014e10(e->info);
        if (a || (b & 0x4000))
            func_0602a810(e);
        break;
    }
}
