#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern int D_0606494c, D_06074a40[];
extern short D_060b1270[];
extern char D_06063dd0[];
extern int func_06036a34(), func_06013018(), func_060128ac(), func_0601282c(), func_0602c7d8(), func_06015310(), func_06014e10(), func_06036d5c();
extern short func_060365f8();
extern void func_0601f14c(), func_0602a7d4(), func_06036c94(), func_06036ac8(), func_06036b00(), func_0603e818(), func_0601e044(), func_0603695c();
extern void func_06036e70(), func_06036f58(), func_06037480(), func_060371bc();

typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
extern hit_t D_06074cc0[];
extern ent_t *D_06074a2c;
extern int D_06074a24, D_06063f04[];
extern short D_06063e06[];
extern ent_t *func_060368dc();
extern int func_0604b75c(), func_0604b710();
extern void func_0602b9f4(), func_0601e6c8(), func_06018288(), func_0603e89c(), func_0602a7c4();

/* a flash of light that dies away along "curve" */
static __inline__ ent_t *glow(int sect, int x, int y, int z, int *curve, int speed)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_0601e6c8, 39, 1);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, 0, 167, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos.x = x;
    e->info->pos.y = y;
    e->info->pos.z = z;
    e->f20 = (int)D_06063e06;
    e->f28 = (int)curve;
    e->f32 = (ent_t *)speed;
    func_06018288(e->info, curve[0] >> 16, curve[4] >> 16, curve[8] >> 16);
    *(int *)&e->path[0] = 0;
    return e;
}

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
                func_0602a664(e, D_060b1540);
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

/* start to move: go to the list of things that get time steps */
static __inline__ void arrive(ent_t *e)
{
    if (!S16(e, 60) && !(e->info->flags & 128)) {
        func_0602a664(e, D_060b1540);
        S16(e, 60) = 1;
    }
}

/* Spawn: jumps at the player, and blows up when it dies.
   What e + 24 says it is doing: 0 looking for the player, 1 taking off, 2 in the air, 3 landing,
   4 blowing up. */
void func_06023aec(ent_t *me, int msg, int a, ent_t *b)
{
    ent_t *e = me;
    int hit = 0, r = 0;

    switch (msg) {
    /* hurt */
    case 10:
        arrive(e);
        /* killed */
        if (func_06036a34(e, a, b, 0)) {
            func_06036d28(e, 4);
            tell(e);
            e->info->vel.x = 0;
            e->info->vel.y = 0;
            e->info->vel.z = 0;
        }
        break;
    case 11:
        func_06036b00(e, a);
        break;
    /* a signal */
    case 12:
        wake(e, a);
        break;
    /* the player can see it: show the right side of it, and wake up */
    case 5:
        arrive(e);
        func_0603695c(e);
        e->info->s74 = func_060365f8(e->info->sect);
        e->info->f76 = func_06013018(0x5a0000 - e->info->f32);
        break;
    /* one step of time: move, and go to the next picture. r holds marks that belong to the picture:
       0x4000 the last one, 128 the blow or the shot */
    case 0:
        /* steps before it can hurt again */
        if (S16(e, 64))
            S16(e, 64)--;
        if (S16(e, 24)) {
            hit = func_06015310(e->info);
            r = func_06014e10(e->info);
        }
        switch (S16(e, 24)) {
        case 0:
            /* look: not for a player with the Ring of Shadows */
            if (!e->f32) {
                e->f32 = func_060368dc(e->info, 0x7080000);
                if (e->f32 && D_06074a24)
                    e->f32 = 0;
                if (e->f32)
                    func_06036c94(e, 0);
            }
            if (!e->f32)
                break;
            /* jump: at the player, or just anywhere when it has hurt someone a moment ago */
            func_06036d28(e, 1);
            if (!S16(e, 64))
                func_0603683c(e, D_06074a2c);
            else
                e->info->f32 = func_06013018(func_0601312c() << 16);
            e->info->vel.x = (func_0604b75c(e->info->f32) << 3) + (func_0604b75c(e->info->f32) << 2);
            e->info->vel.z = (func_0604b710(e->info->f32) << 3) + (func_0604b710(e->info->f32) << 2);
            e->info->vel.y = 0x70000;
            break;
        case 1:
            if (r & 0x4000)
                func_06036d28(e, 2);
            break;
        case 2:
            /* back on the ground */
            if (hit & 0x20000)
                func_06036d28(e, 3);
            /* bumped into its enemy: 12 to 19 harm, then not again for 80 steps */
            else if ((hit & 0x80000) && D_06074cc0[hit & 0xffff].ent == e->f32 && !S16(e, 64)) {
                func_0602a7c4(e->f32, 10, (func_0601312c() & 7) + 12, e);
                func_06036c94(e, 2);
                S16(e, 64) = 80;
            }
            break;
        case 3:
            if (r & 0x4000) {
                func_06036d28(e, 0);
                func_06036c94(e, 1);
            }
            break;
        /* blow up: 80 harm close by, less further away */
        case 4:
            if (r & 0x4000) {
                func_0602b9f4(e, e, e->info, e->info->sect, 80, 0, 0);
                func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, 36, 80000, 0, 0);
                glow(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, D_06063f04, 0x1000);
                func_0603e89c(e->info, e->info->sect);
                func_0602a810(me);
            }
            break;
        }
        break;
    }
}
