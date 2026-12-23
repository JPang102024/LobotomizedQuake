#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern int D_0606494c, D_06074a40[];
extern short D_060b1270[];
extern char D_06063dd0[];
extern int func_06036a34(), func_06013018(), func_060128ac(), func_0601282c(), func_0602c7d8(), func_06015310(), func_06014e10(), func_06036d5c();
extern short func_060365f8();
extern void func_0601f14c(), func_0602a7d4(), func_06036c94(), func_06036ac8(), func_06036b00(), func_0603e818(), func_0601e044(), func_0603695c();
extern void func_06036e70(), func_06036f58(), func_0602a7c4(), func_06037480(), func_060371bc();

typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
extern hit_t D_06074cc0[];
extern ent_t *func_060368dc();
extern int func_0604b75c(), func_0604b710(), func_060370d8(), func_060368b8();

/* a flash, sparks and a bang, for a monster that appears */
static __inline__ void explode(vec_t *p, int sect)
{
    func_0603e818(p, sect);
    func_0601e784(sect, p->x, p->y, p->z, D_06063dd0, 0x3000);
    func_0601e044(0, p, D_060b1270[164]);
}

/* A monster that waits out of sight comes out when its number is called (not in an easy game). */
static __inline__ void wake(ent_t *e, int msg)
{
    int k;

    if (!(D_06074a40[7] & 4)) {
        k = ((unsigned char *)e)[27];
        if (msg == k + 9000 || msg == k + 7000) {
            if (e->info->flags & 128) {
                e->info->flags &= ~167;
                explode(&e->info->pos, e->info->sect);
            }
        }
    }
}

/* tell the others that this one is dead */
static __inline__ void tell(ent_t *e)
{
    if (S8(e, 26) & 2)
        func_0602a7d4(D_060c2620, 12, ((unsigned char *)e)[27] + 9000, 0);
}

/* disappear in a puff of sparks */
static __inline__ void puff(ent_t *e)
{
    vec_t v;

    v = e->info->pos;
    v.y -= e->info->radius >> 1;
    func_0602a810(e);
    func_0603e818(&v, e->info->sect);
}

/* start to move: go to the list of things that get time steps */
static __inline__ void arrive(ent_t *e)
{
    if (!S8(e, 58) && !(e->info->flags & 128)) {
        func_0602a664(e, D_060b1540);
        S8(e, 58) = 1;
    }
}

/* Rotfish: swims towards the player and bites.
   What e + 24 says it is doing: 0 waiting, 1 swimming, 2 biting, 3 following a path, 5 dying,
   6 dead. */
void func_0601f754(ent_t *me, int msg, int a, ent_t *b)
{
    ent_t *e = me;
    int hit = 0, r = 0;

    switch (msg) {
    /* hurt */
    case 10:
        arrive(e);
        if (!func_06036a34(e, a, b, 0))
            break;
        if (S16(e, 24) == 5 || S16(e, 24) == 6)
            break;
        /* killed: sink, and lie there for 10 seconds */
        e->info->f52 = 0x2800;
        func_06036d28(e, 5);
        tell(e);
        func_06036c94(e, 2);
        S16(e, 56) = 300;
        func_06036ac8(e);
        break;
    /* a signal */
    case 12:
        wake(e, a);
        break;
    /* the player can see it: show the right side of it, and wake up */
    case 5:
        arrive(e);
        func_0603695c(e);
        e->info->f76 = func_06013018(0xb40000 - e->info->f32);
        break;
    /* its enemy is dead: forget it */
    case 25:
        if (a == (int)e->f32)
            e->f32 = 0;
        break;
    case 11:
        func_06036b00(e, a);
        break;
    /* one step of time: move, and go to the next picture. r holds marks that belong to the picture:
       0x4000 the last one, 128 the blow or the shot */
    case 0:
        if (S16(e, 24)) {
            hit = func_06015310(e->info);
            r = func_06014e10(e->info);
            if (!e->f32 && S16(e, 24) != 5 && S16(e, 24) != 6)
                func_06036d28(e, 0);
        }
        /* swim up or down to the height of its enemy */
        if (S16(e, 24) == 1 && S16(e, 54) == -1 && (S16(e, 30) & 7) == (D_0606494c & 7)) {
            if (e->f32) {
                if (e->info->pos.y < e->f32->info->pos.y - 0xa0000)
                    e->info->vel.y = 0x10000;
                else if (e->info->pos.y > e->f32->info->pos.y + 0xa0000)
                    e->info->vel.y = -0x10000;
                else
                    e->info->vel.y = 0;
            } else
                e->info->vel.y = 0;
        }
        switch (S16(e, 24)) {
        /* wait: look for the player now and then */
        case 0:
            if ((S16(e, 30) & 15) != (D_0606494c & 15))
                break;
            e->info->vel.x = 0;
            e->info->vel.y = 0;
            if (!e->f32)
                e->f32 = func_060368dc(e->info, 0x3840000);
            if (!e->f32)
                break;
            func_06036c94(e, 0);
            func_0603683c(e, e->f32);
            func_06036d28(e, 1);
            break;
        /* swim */
        case 1:
            /* bumped into its enemy: bite */
            if ((hit & 0x80000) && D_06074cc0[hit & 0xffff].ent == e->f32) {
                func_0603683c(e, e->f32);
                func_06036d28(e, 2);
                e->info->vel.x = 0;
                e->info->vel.y = 0;
                e->info->vel.z = 0;
                break;
            }
            if ((S16(e, 30) & 15) != (D_0606494c & 15))
                break;
            /* now and then: what next? 3 give up, 2 go round a corner, 1 enemy in sight, 0 wander */
            switch (func_060370d8(e, 1, 1)) {
            case 3:
                func_06036d28(e, 0);
                e->f32 = 0;
                break;
            case 2:
                e->info->vel.x = 0;
                e->info->vel.z = 0;
                func_06036d28(e, 3);
                return;
            case 1:
                func_0603683c(e, e->f32);
                if (func_0601312c() & 1)
                    func_06036d28(e, 2);
                else
                    func_06036d28(e, 1);
                break;
            case 0:
                if ((S16(e, 30) & 31) == (D_0606494c & 31))
                    e->info->f32 = (short)func_0601312c() * 360;
                break;
            }
            e->info->vel.x = func_0604b75c(e->info->f32) << 2;
            e->info->vel.z = func_0604b710(e->info->f32) << 2;
            break;
        /* the bite: up to 7 harm within 150 units */
        case 2:
            if (!(r & 0x4000))
                break;
            if (func_060368b8(e->info, e->f32->info) <= 0x95ffff) {
                func_0603683c(e, e->f32);
                func_0602a7c4(e->f32, 10, func_0601312c() & 7, e);
                func_06036c94(e, 1);
            }
            func_06036d28(e, 1);
            break;
        /* steer round corners, looking once every 16 steps */
        case 3:
            if ((S16(e, 30) & 15) == (D_0606494c & 15) && func_06036d5c(e, 1, 2)) {
                func_06036d28(e, 1);
                e->info->vel.x = 0;
                e->info->vel.y = 0;
                e->info->vel.z = 0;
            }
            break;
        case 4:
            break;
        /* dying: when it reaches the ground, count down and disappear */
        case 5:
        case 6:
            if ((hit & 0x20000) && S16(e, 24) == 6) {
                e->info->flags |= 39;
                if (!S16(e, 56)) {
                    puff(me);
                    break;
                }
                S16(e, 56)--;
            }
            if (r & 0x4000) {
                func_06036d28(e, 6);
                func_0603695c(e);
            }
            break;
        }
        break;
    }
}
