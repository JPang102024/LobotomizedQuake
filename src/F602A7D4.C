#include "ENT.H"
#include "PAD.H"

/* send a message to everything in a list */
void func_0602a7d4(ent_t *list, int a, int b, int c)
{
    ent_t *e;

    for (e = list->next; e; e = e->next)
        e->think(e, a, b, c);
}
MORE_FOLLOWS
