#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern int D_0606494c, D_06074a40[];
extern short D_060b1270[];
extern char D_06063dd0[];
extern int func_06036a34(), func_06013018(), func_060128ac(), func_0601282c(), func_0602c7d8(), func_06015310(), func_06014e10(), func_06036d5c();
extern short func_060365f8();
extern int func_0604b75c(), func_0604b710(), func_060368b8(), func_06036734();
extern void func_0602a7c4(), func_0602b9f4(), func_0601e6c8(), func_06018288(), func_06013054(), func_0603ea50(), func_0603e924(), func_0601df28(), func_06039b40(), func_0600ead8();
extern void func_0601f14c(), func_0602a7d4(), func_06036c94(), func_06036ac8(), func_06036b00(), func_0603e818(), func_0601e044(), func_0603695c();
extern void func_06036e70(), func_06036f58(), func_06037480(), func_060371bc();

typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
extern hit_t D_06074cc0[];
typedef struct { unsigned short v[4]; short next, flags, len, quad, pad[8]; int d; void *obj; } wall_t;   /* 40 bytes */
typedef struct { short a[8], flags, pad[5]; } sect_t;     /* 28 bytes */
extern wall_t *D_0607459c;
extern sect_t *D_060745b8;
/* does the floor or wall that was hit have the mark 0x200? Then a dead body does not come to rest on it */
static __inline__ int soft(int hit)
{
    wall_t *w = &D_0607459c[hit & 0xffff];

    return w->flags & 0x200;
}
extern ent_t *D_06074a2c, *func_060368dc();
extern int D_06074a24;

extern ent_t *func_0601ecf8(int, vec_t *, vec_t *, int, int, int, int, int, int, char, char, char);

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

/* start to move: go to the list of things that get time steps */
static __inline__ void join(ent_t *e)
{
    if (!S8(e, 64) && !(e->info->flags & 128)) {
        func_0602a664(e, D_060b1540);
        S8(e, 64) = 1;
    }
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

/* Scrag (wizard): flies about, and spits at the player.
   What e + 24 says it is doing: 0 waiting, 1 looking for someone, 2 deciding, 3 flying closer,
   4 and 5 circling left or right, 6 spitting, 7 dying, 8 dead. */
void func_06020708(ent_t *me, int msg, int a, ent_t *b)
{
    ent_t *e = me;
    int hit = 0, r = 0;

    switch (msg) {
    /* hurt */
    case 10:
        join(e);
        hit = func_06036a34(e, a, b, -40);
        /* killed: fall down, and lie there for 10 seconds */
        if (hit == 1) {
            if (S16(e, 24) == 7 || S16(e, 24) == 8)
                break;
            func_06036c94(e, 3);
            func_06036d28(e, 7);
            e->info->f52 = 0xa000;
            tell(e);
            S16(e, 62) = 300;
            func_06036ac8(e);
        /* hit so hard that it bursts */
        } else if (hit == 2) {
            func_0601f14c(e, 7);
            tell(e);
            func_0602a810(me);
        } else {
            /* only hurt: circle to one side for 2 seconds */
            if (S16(e, 24) == 7 || S16(e, 24) == 8)
                break;
            func_06036c94(e, 2);
            if (func_0601312c() & 1)
                func_06036d28(e, 4);
            else
                func_06036d28(e, 5);
            S16(e, 60) = 60;
        }
        break;
    case 12:
        wake(e, a);
        break;
    /* the player sees it: wake up */
    case 5:
        join(e);
        if (!S16(e, 24))
            func_06036d28(e, 1);
        e->info->s74 = func_060365f8(e->info->sect);
        break;
    /* its enemy is dead: forget it */
    case 25:
        if (a == (int)e->f32)
            e->f32 = 0;
        break;
    case 11:
        func_06036b00(e, a);
        break;
    case 0:
        r = func_06014e10(e->info);
        hit = func_06015310(e->info);
        /* no enemy any more: look for one */
        if (S16(e, 24) && S16(e, 24) != 7 && S16(e, 24) != 8 && !e->f32)
            func_06036d28(e, 1);
        switch (S16(e, 24)) {
        /* look: not for someone under water, nor for a player with the Ring of Shadows */
        case 1:
            if (!e->f32)
                e->f32 = func_060368dc(e->info, 0x7080000);
            if (!e->f32)
                break;
            if ((D_060745b8[e->f32->info->sect].flags & 1) || (e->f32 == D_06074a2c && D_06074a24)) {
                e->f32 = 0;
                break;
            }
            func_06036d28(e, 2);
            func_06036c94(e, 0);
            S16(e, 60) = 0;
            func_0603683c(e, e->f32);
            e->info->f76 = func_06013018(0x5a0000 - e->info->f32);
            e->info->vel.x = func_0604b75c(e->info->f32);
            e->info->vel.z = func_0604b710(e->info->f32);
            break;
        /* one time in two spit; else fly closer if far away (300 units), or circle */
        case 2:
            if (func_0601312c() & 1) {
                func_0603683c(e, e->f32);
                e->info->f76 = func_06013018(0x5a0000 - e->info->f32);
                hit = 6;
                func_06036c94(e, 1);
            } else if (func_060128ac(e->info->pos.x - e->f32->info->pos.x, e->info->pos.y - e->f32->info->pos.y, e->info->pos.z - e->f32->info->pos.z) > 0x12c0000 && (func_0601312c() & 1)) {
                hit = 3;
                S16(e, 60) = 30;
            } else if (func_0601312c() & 1)
                hit = 4;
            else
                hit = 5;
            S16(e, 60) = 40;
            func_06036d28(e, hit);
            break;
        /* closer, and to the same height */
        case 3:
            e->info->vel.x = func_0604b75c(e->info->f32);
            e->info->vel.z = func_0604b710(e->info->f32);
            e->info->vel.y = (e->f32->info->pos.y - e->info->pos.y) >> 4;
            if (!S16(e, 60)--)
                func_06036d28(e, 2);
            break;
        /* round the enemy, with its face to it */
        case 4:
            func_0603683c(e, e->f32);
            e->info->f76 = func_06013018(0x5a0000 - e->info->f32);
            e->info->f32 = func_06013018(e->info->f32 + 0x5a0000);
            e->info->vel.x = func_0604b75c(e->info->f32) << 1;
            e->info->vel.z = func_0604b710(e->info->f32) << 1;
            e->info->vel.y = (e->f32->info->pos.y - e->info->pos.y) >> 5;
            if (!S16(e, 60)--)
                func_06036d28(e, 2);
            break;
        case 5:
            func_0603683c(e, e->f32);
            e->info->f76 = func_06013018(0x5a0000 - e->info->f32);
            e->info->f32 = func_06013018(e->info->f32 - 0x5a0000);
            e->info->vel.x = func_0604b75c(e->info->f32) << 1;
            e->info->vel.z = func_0604b710(e->info->f32) << 1;
            e->info->vel.y = (e->f32->info->pos.y - e->info->pos.y) >> 5;
            if (!S16(e, 60)--)
                func_06036d28(e, 2);
            break;
        /* the picture in which it spits (128) sends the shot off */
        case 6:
            e->info->vel.x = 0;
            e->info->vel.y = 0;
            e->info->vel.z = 0;
            if (r & 128) {
                vec_t d, v;
                int k;

                func_0603683c(e, e->f32);
                e->info->f76 = func_06013018(0x5a0000 - e->info->f32);
                func_06037480(e->info, e->f32->info, &v, &d, 0x2d0000, 4);
                k = func_06036734(e->info, e->f32->info);
                func_0601ecf8(e->info->sect, &v, &d, (int)e, e->info->f76, -k, 75, 9, 0, 0, 0, 0);
            }
            if (r & 0x4000) {
                /* One time in two spit again. The mark in e + 56 looks meant to allow this only once, but it is
                   cleared again right after, so it can go on */
                if ((func_0601312c() & 1) && !S32(e, 56)) {
                    func_06036d28(e, 6);
                    S32(e, 56) = 1;
                } else
                    func_06036d28(e, 2);
                S32(e, 56) = 0;
            }
            break;
        /* dying: when it reaches the ground, count down and disappear */
        case 7:
        case 8:
            if (((hit & 0x20000) || (e->info->flags & 32)) && S16(e, 24) == 8 && !soft(hit)) {
                e->info->flags |= 39;
                if (!S16(e, 62)) {
                    puff(me);
                    break;
                }
                S16(e, 62)--;
            }
            if (r & 0x4000) {
                func_06036d28(e, 8);
                func_0603695c(e);
                e->info->flags |= 7;
            }
            break;
        }
        break;
    }
}
