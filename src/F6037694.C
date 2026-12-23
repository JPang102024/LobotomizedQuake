#include "ENT.H"
#include "PAD.H"
extern void func_0601523c();

/* move a part of the level up by d */
void func_06037694(ent_t *e, int d)
{
    int old = e->f28 >> 16;

    e->f28 += d;
    func_0601523c(*(short *)&e->info, 0, (e->f28 >> 16) - old, 0);
}
