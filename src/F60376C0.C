#include "ENT.H"
#include "PAD.H"
extern void func_0601523c();

/* move a part of the level to height v */
void func_060376c0(ent_t *e, int v)
{
    int old = e->f28 >> 16;

    e->f28 = v << 16;
    func_0601523c(*(short *)&e->info, 0, (e->f28 >> 16) - old, 0);
}
