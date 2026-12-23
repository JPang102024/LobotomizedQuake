#include "ENT.H"
#include "PAD.H"
extern void func_0601523c();

/* move a part of the level to x = v */
void func_06037714(ent_t *e, int v)
{
    int old = e->f28 >> 16;

    e->f28 = v << 16;
    func_0601523c(*(short *)&e->info, (e->f28 >> 16) - old, 0, 0);
}
