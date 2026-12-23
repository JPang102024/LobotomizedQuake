#include "ENT.H"
#include "PAD.H"
extern void func_0601523c();

/* move a part of the level along z by d */
void func_0603773c(ent_t *e, int d)
{
    int old = e->f28 >> 16;

    e->f28 += d;
    func_0601523c(*(short *)&e->info, 0, 0, (e->f28 >> 16) - old);
}
