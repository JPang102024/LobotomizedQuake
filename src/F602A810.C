#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern ent_t *D_060c2624;
extern int D_0606a48c;
extern struct { ent_t *e, *at; } D_0606a0a4[];
extern void func_0602a80c();

static __inline__ void free_later(ent_t *e, ent_t *at)
{
    D_0606a0a4[D_0606a48c].e = e;
    D_0606a0a4[D_0606a48c].at = at;
    D_0606a48c++;
}

/* remove an entity: tell it and everyone else, then queue it for the free list */
void func_0602a810(ent_t *e)
{
    ent_t *o;
    int kind, type;

    e->think(e, 11, e, 0);
    kind = e->kind;
    e->kind = 0x2004;
    e->think = func_0602a80c;
    type = e->type;
    e->type = 100;
    free_later(e, D_060c2624);
    if (type == 5 || (kind >= 7 && kind <= 12)) {
        for (o = ((ent_t *)D_060b1540)->next; o; o = o->next)
            o->think(o, 11, e, 0);
        for (o = ((ent_t *)D_060c2620)->next; o; o = o->next)
            o->think(o, 11, e, 0);
    }
}
