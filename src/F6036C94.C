#include "ENT.H"
extern short D_060b1270[];
extern void func_0601e044();

/* one of the sounds of e's kind, from where it is */
void func_06036c94(ent_t *e, int n)
{
    func_0601e044(e->info, e->info, D_060b1270[e->kind] + n);
}
