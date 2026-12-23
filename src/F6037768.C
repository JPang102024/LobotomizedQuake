#include "ENT.H"
#include "PAD.H"
extern void func_0601523c();

/* move a part of the level to z = v */
void func_06037768(ent_t *e, int v)
{
    int old = e->f28 >> 16;

    e->f28 = v << 16;
    func_0601523c(*(short *)&e->info, 0, 0, (e->f28 >> 16) - old);
}

/* does nothing */
void func_06037794(void)
{
}
