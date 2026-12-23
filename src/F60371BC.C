#include "ENT.H"
#include "SPAWN.H"
extern int D_0606494c;
typedef struct { int pad[14]; ent_t *ent; int pad2[6]; } hit_t;   /* 84 bytes */
extern hit_t D_06074cc0[];
extern short *D_060b0a20;
extern short func_0601312c();
extern int func_060128ac(), func_0601282c(), func_0604b75c(), func_0604b710(), func_06013018();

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

static __inline__ void anim(ent_t *e, int n)
{
    S16(e, 24) = n;
    e->info->s70 = D_060b0a20[e->kind] + (((short *)e->f20)[n] & 0x7fff);
    e->info->f40 = 0;
}

static __inline__ void stop(ent_t *e)
{
    e->info->vel.x = 0;
    e->info->vel.z = 0;
}

static __inline__ int noise(int n)
{
    return (func_0601312c() << 16) >> n;
}

#define GO(e, speed) { (e)->info->vel.x = func_0604b75c((e)->info->f32) << speed; (e)->info->vel.z = func_0604b710((e)->info->f32) << speed; }

/* monster on the move: what to do after hitting 'hit', and now and then which way to go */
void func_060371bc(ent_t *e, int hit, int arg, int speed)
{
    if (hit & 0x80000) {
        if (D_06074cc0[hit & 0xffff].ent == e->f32) {
            anim(e, 2);
            stop(e);
        }
    }
    if (hit & 0x40000) {
        e->info->f32 = angle(&e->f32->info->pos, &e->info->pos);
        GO(e, speed);
    }
    if ((S16(e, 30) & 15) != (D_0606494c & 15))
        return;
    switch (func_060370d8(e, 1, 0)) {
    case 3:
        anim(e, 0);
        e->f32 = 0;
        break;
    case 0:
        if ((S16(e, 30) & 31) != (D_0606494c & 31))
            break;
        e->info->f32 = func_06013018(func_0601312c() * 360);
        GO(e, speed);
        break;
    case 2:
        stop(e);
        anim(e, 5);
        break;
    case 1:
        e->info->f32 = angle(&e->f32->info->pos, &e->info->pos);
        arg = dist(&e->info->pos, &e->f32->info->pos);
        if ((func_0601312c() & 32) && arg > 0xc80000) {
            e->info->f32 = angle(&e->f32->info->pos, &e->info->pos);
            anim(e, 3);
            stop(e);
        } else {
            e->info->f32 = func_06013018(e->info->f32 + noise(10));
            GO(e, speed);
        }
        break;
    }
}
