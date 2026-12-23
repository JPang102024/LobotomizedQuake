#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { char pad[16]; short flags, pad2[5]; } sec_t;
extern sec_t *D_060745b8;
extern ent_t *D_06074a2c;
extern int D_06074a24;

static __inline__ int dist(vec_t *a, vec_t *b)
{
    return func_060128ac(a->x - b->x, a->y - b->y, a->z - b->z);
}

/* What can e do about its enemy? 0 nothing, so wander; 1 it sees it; 2 it does not see it, but there is a
   way to it (put in e->path); 3 too far away. Nobody sees a player with the Ring of Shadows, and
   monsters on land and enemies in the water leave each other alone. */
int func_060370d8(ent_t *e, int hear, int arg)
{
    int d;

    if (e->info->flags & 16) {
        if (!(e->f32->info->flags & 16))
            return 0;
    } else {
        if (D_060745b8[e->f32->info->sect].flags & 1)
            return 0;
    }
    if (e->f32 != D_06074a2c || D_06074a24 == 0)
        if (func_0602c7d8(e->info, e->f32->info))
            return 1;
    d = dist(&e->info->pos, &e->f32->info->pos);
    if (d <= 0x6400000) {
        if (D_06074a24 == 0 && hear)
            if (func_0602c994(e, e->f32, arg))
                return 2;
        if (d <= 0x3e80000)
            return 0;
    }
    return 3;
}
