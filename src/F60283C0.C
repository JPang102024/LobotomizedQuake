#include "ENT.H"
#include "PAD.H"
extern void func_0601358c(), func_0602a810(), func_0602a7c4();

/* a blow from above: plays over someone's head, then hurts them */
void func_060283c0(ent_t *e, int msg, ent_t *who)
{
    ent_t **own = (ent_t **)&e->path[0];

    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == *(ent_t **)&e->path[0])
            *(ent_t **)&e->path[0] = 0;
        if (who == e)
            func_0601358c(e->info);
        break;
    case 0:
        if (func_06014e10(e->info) & 0x4000) {
            if (*(ent_t **)&e->path[0])
                func_0602a7c4(*(ent_t **)&e->path[0], 10, *(int *)&e->path[2], e);
            func_0602a810(e);
        }
        break;
    }
}
