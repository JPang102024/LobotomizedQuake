#include "ENT.H"
extern short D_060b1270[];
extern void func_0601e044();

void func_06036c94(ent_t *e, int n)
{
    func_0601e044(e->info, e->info, D_060b1270[e->kind] + n);
}
