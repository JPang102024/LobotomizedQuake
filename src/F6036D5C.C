#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short *D_060b0a20;
extern vec_t func_06036b2c();

/* do something else: n is the new stage; start its first picture */
static __inline__ void set_state(ent_t *e, int n)
{
    S16(e, 24) = n;
    e->info->s70 = D_060b0a20[e->kind] + (((short *)e->f20)[n] & 0x7fff);
    e->info->f40 = 0;
}

/* Follow an enemy that is out of sight, from one sector to the next along a path.
   fly = also go up and down. Returns 1 when it is over: the enemy is in sight, or there is no path. */
int func_06036d5c(ent_t *e, int fly, int speed)
{
    vec_t v;
    int r;

    /* no enemy: wait */
    if (e->f32 == 0) {
        set_state(e, 0);
        e->state = -1;
        return 0;
    }
    r = func_0602c7d8(e->info, e->f32->info);
    if (r) {
        e->state = -1;
        return 1;
    }
    if (e->state == -1)
        return 1;
    v = func_06036b2c(e);
    if (e->state == -1)
        return 0;
    e->info->vel.x = func_0604b75c(e->info->f32) << speed;
    e->info->vel.z = func_0604b710(e->info->f32) << speed;
    if (fly) {
        if (e->info->pos.y < v.y - 0xa0000)
            e->info->vel.y = 0x10000;
        else if (v.y > e->f32->info->pos.y + 0xa0000)
            e->info->vel.y = -0x10000;
        else
            e->info->vel.y = 0;
    }
    return 0;
}
