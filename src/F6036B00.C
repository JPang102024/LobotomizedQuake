#include "ENT.H"
#include "PAD.H"
extern void func_0601358c();

/* b was removed: if it is a itself clean up, if it is a's enemy forget it */
void func_06036b00(ent_t *a, ent_t *b)
{
    if (b == a)
        func_0601358c(a->info);
    if (b == a->f32)
        a->f32 = 0;
}
