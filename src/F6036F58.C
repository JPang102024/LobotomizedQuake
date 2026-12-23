#include "ENT.H"
#include "SPAWN.H"
extern int D_0606494c;
extern ent_t *D_06074a2c;
extern short D_060b1270[], *D_060b0a20;
extern int func_060128ac(), func_0602c7d8(), func_0601282c(), func_0604b75c(), func_0604b710();
extern void func_0601e044();

static __inline__ int dist(vec_t *a, vec_t *b)
{
    return func_060128ac(a->x - b->x, a->y - b->y, a->z - b->z);
}

static __inline__ int angle(vec_t *a, vec_t *b)
{
    int dx = a->x - b->x;
    int dz = a->z - b->z;

    return func_0601282c(dx, dz);
}

/* the player, if within max and in sight */
static __inline__ ent_t *see(info_t *i, int max)
{
    if (dist(&i->pos, &D_06074a2c->info->pos) > max)
        return 0;
    return func_0602c7d8(i, D_06074a2c->info) ? D_06074a2c : 0;
}

/* do something else: n is the new stage; start its first picture */
static __inline__ void anim(ent_t *e, int n)
{
    S16(e, 24) = n;
    e->info->s70 = D_060b0a20[e->kind] + (((short *)e->f20)[n] & 0x7fff);
    e->info->f40 = 0;
}

/* A monster that waits: look for the player and start walking towards them.
   It looks once every 32 steps. Each monster has its own number (e + 30), so they do not all
   look in the same step, which would slow the game down. */
void func_06036f58(ent_t *e, int speed, int snd)
{
    if ((S16(e, 30) & 31) != (D_0606494c & 31))
        return;
    e->info->vel.x = 0;
    e->info->vel.z = 0;
    if (!e->f32)
    {
        /* how far it can see: 1600 units, or 600 for kind 17 */
        if (e->kind == 17)
            e->f32 = see(e->info, 0x2580000);
        else
            e->f32 = see(e->info, 0x6400000);
    }
    if (e->f32) {
        if (snd >= 0)
            func_0601e044(e->info, e->info, D_060b1270[e->kind] + snd);
        anim(e, 1);
        e->info->f32 = angle(&e->f32->info->pos, &e->info->pos);
        e->info->vel.x = func_0604b75c(e->info->f32) << speed;
        e->info->vel.z = func_0604b710(e->info->f32) << speed;
    }
}
