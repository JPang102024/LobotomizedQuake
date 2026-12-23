#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_060b1270[], *D_060b0a20;
extern ent_t *D_06074a2c;
extern void func_0601e044();

#include "SPAWN.H"
/* do something else: n is the new stage; start its first picture */
static __inline__ void set_state(ent_t *e, int n)
{
    S16(e, 24) = n;
    e->info->s70 = D_060b0a20[e->kind] + (((short *)e->f20)[n] & 0x7fff);
    e->info->f40 = 0;
}

/* Wake up: if the player is in sight, make a sound (snd, -1 for none) and go after them.
   The speed is 2 to the power "speed", in units for each step. */
void func_06036e70(ent_t *e, int speed, int snd)
{
    int dx, dz;

    if (func_0602c7d8(e->info, D_06074a2c->info))
        e->f32 = D_06074a2c;
    if (e->f32) {
        if (snd >= 0)
            func_0601e044(e->info, e->info, D_060b1270[e->kind] + snd);
        set_state(e, 1);
        dx = e->f32->info->pos.x - e->info->pos.x;
        dz = e->f32->info->pos.z - e->info->pos.z;
        e->info->f32 = func_0601282c(dx, dz);
        e->info->vel.x = func_0604b75c(e->info->f32) << speed;
        e->info->vel.z = func_0604b710(e->info->f32) << speed;
    }
}
