#include "ENT.H"
#include "PAD.H"
extern void func_0601523c();

/* move a part of the level along x by d */
void func_060376ec(ent_t *e, int d)
{
    int old = e->f28 >> 16;

    e->f28 += d;
    func_0601523c(*(short *)&e->info, (e->f28 >> 16) - old, 0, 0);
}
