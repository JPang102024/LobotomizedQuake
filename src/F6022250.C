#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern int D_0606494c, D_06074a40[];
extern short D_060b1270[];
extern char D_06063dd0[];
extern int func_06036a34(), func_06013018(), func_0601e464(), func_060128ac(), func_0601282c(), func_0602c7d8(), func_06015310(), func_06014e10(), func_06036d5c();
extern short func_060365f8();
extern int func_0604b75c(), func_0604b710(), func_060368b8(), func_06036734();
extern void func_0602a7c4(), func_0602b9f4(), func_0601e6c8(), func_06018288(), func_06013054(), func_0603ea50(), func_0603e924(), func_0601df28(), func_06039b40(), func_0600ead8();
extern void func_0601f14c(), func_0602a7d4(), func_06036c94(), func_06036ac8(), func_06036b00(), func_0603e818(), func_0601e044(), func_0603695c();
extern void func_06036e70(), func_06036f58(), func_06037480(), func_060371bc();

typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
extern hit_t D_06074cc0[];

extern short D_06063e06[];
extern int D_06063ea0[];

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

/* disappear in a puff of sparks */
static __inline__ void puff(ent_t *e)
{
    vec_t v;

    v = e->info->pos;
    v.y -= e->info->radius >> 1;
    func_0602a810(e);
    func_0603e818(&v, e->info->sect);
}

/* Grunt: shoots at the player.
   What e + 24 says it is doing: 0 waiting, 1 walking, 2 and 3 shooting, 4 hurt,
   5 following a path, 6 dying, 7 dead. */
void func_06022250(ent_t *me, int msg, int a, ent_t *b)
{
    ent_t *e = me;
    vec_t d, at;
    int s;
    int hit = 0, r = 0;

    switch (msg) {
    /* hurt */
    case 10:
        r = func_06036a34(e, a, b, -35);
        /* killed: lie there for 10 seconds */
        if (r == 1 && S16(e, 24) != 6 && S16(e, 24) != 7) {
            func_06036d28(e, 6);
            func_06036c94(e, 3);
            e->info->flags |= 7;
            tell(e);
            S16(e, 66) = 300;
            func_06036ac8(e);
        /* hit so hard that it bursts */
        } else if (r == 2 && S16(e, 24) != 6 && S16(e, 24) != 7) {
            tell(e);
            func_0601f14c(e, 7);
            func_0602a810(me);
        /* only hurt: one time in two it stops for it */
        } else if (S16(e, 24) != 6 && S16(e, 24) != 7 && (func_0601312c() & 1)) {
            func_06036d28(e, 4);
            func_06036c94(e, 2);
        }
        e->info->vel.x = 0;
        e->info->vel.z = 0;
        break;
    /* its enemy is dead: forget it */
    case 25:
        if (a == (int)e->f32)
            e->f32 = 0;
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
        func_0603695c(e);
        e->info->f76 = func_06013018(0x5a0000 - e->info->f32);
        e->info->s74 = func_060365f8(e->info->sect);
        if (e->f32)
            break;
        if (e->info->flags & 128)
            break;
        if (S16(e, 24))
            break;
        func_06036e70(e, 1, 0);
        break;
    /* one step of time: move, and go to the next picture. r holds marks that belong to the picture:
       0x4000 the last one, 128 the blow or the shot */
    case 0:
        if (S16(e, 24)) {
            hit = func_06015310(e->info);
            r = func_06014e10(e->info);
            if (!e->f32 && S16(e, 24) != 6 && S16(e, 24) != 7)
                func_06036d28(e, 0);
        }
        switch (S16(e, 24)) {
        case 0:
            func_06036f58(e, 1, 0);
            break;
        case 4:
            if (r & 0x4000)
                func_06036d28(e, 1);
            break;
        /* shoot */
        case 2:
        case 3:
            if (r & 0x4000)
                func_06036d28(e, 1);
            /* aim in the third picture, and fire later: who keeps moving can get out of the way */
            if (e->info->f40 == 2) {
                func_0603683c(e, e->f32);
                S32(e, 56) = -e->info->f76;
                S32(e, 60) = func_06013018(func_06036734(e->info, e->f32->info));
            }
            /* fire: 4 to 19 harm if the aim is still right, else sparks on the wall */
            if (r & 128) {
                func_06013054(S32(e, 56), S32(e, 60), &d);
                r = func_0602c500(e->info, &d, e->info, e->info->sect, &at, &s);
                func_06036c94(e, 1);
                if ((r & 0x80000) && D_06074cc0[r & 0xffff].ent == e->f32)
                    func_0602a7c4(e->f32, 10, (func_0601312c() & 15) + 4, e);
                else if (r & 0x40000)
                    func_0603ea50(&at, s, 1, 4);
                glow(e->info->sect, e->info->pos.x, e->info->pos.y, e->info->pos.z, D_06063ea0, 0x3000);
            }
            break;
        /* walk; func_060371bc chooses what to do next */
        case 1:
            func_060371bc(e, hit, r, 1);
            break;
        /* steer round corners, looking once every 16 steps */
        case 5:
            if ((S16(e, 30) & 15) == (D_0606494c & 15) && func_06036d5c(e, 0, 1))
                func_06036d28(e, 1);
            break;
        /* fall down */
        case 6:
            if (r & 0x4000) {
                func_06036d28(e, 7);
                func_0603695c(e);
            }
            break;
        /* lie there, leave its ammunition behind, then disappear */
        case 7:
            if (hit & 0x20000) {
                e->info->flags |= 32;
                func_0601e464(e);
            }
            if (S16(e, 66))
                S16(e, 66)--;
            else
                puff(me);
            break;
        }
        break;
    }
}
