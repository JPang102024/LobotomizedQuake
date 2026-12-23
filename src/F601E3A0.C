#include "ENT.H"
typedef struct { char pad[20]; char flags; } sfx_t;
extern ent_t *D_060c2620;
extern void func_0602a684();

/* let a monster wait out of sight if the level says so */
void func_0601e3a0(ent_t *e, sfx_t *s)
{
    if ((s->flags & 1) || (s->flags & 4)) {
        e->info->flags |= 167;
        func_0602a684(e, D_060c2620);
    }
}
