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

/* Zombie: walks up to the player and throws things.
   What e + 24 says it is doing: 0 waiting, 1 walking, 2 and 3 throwing, 4 hurt,
   5 following a path, 6 knocked down (and getting up again).
   Only one blow that takes more than all of its 60 health kills it. Smaller ones never add up,
   because its health goes back to 60 every time. */
void func_060240c8(ent_t *me, int msg, int a, ent_t *b)
{
    ent_t *e = me;
    vec_t v, d;
    int hit = 0, r = 0, n;

    switch (msg) {
    /* hurt */
    case 10:
        r = func_06036a34(e, a, b, 0);
        /* enough in one blow: it bursts */
        if (r == 2) {
            func_0601f14c(e, 6);
            tell(e);
            func_0602a810(me);
            break;
        }
        /* a hard blow knocks it down; a light one does nothing */
        if (S16(e, 24) != 6 && S16(e, 24) != 7) {
            n = S16(e, 28);
            if (n < (func_0601312c() & 15) + 35) {
                func_06036d28(e, 6);
                e->info->flags |= 1;
                e->info->vel.x = 0;
                e->info->vel.z = 0;
                S16(e, 28) = 60;
                func_06036c94(e, 2);
                break;
            }
        }
        S16(e, 28) = 60;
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
        e->info->s74 = func_060365f8(e->info->sect);
        e->info->f76 = func_06013018(0x5a0000 - e->info->f32);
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
        /* waiting, but in the air: let it fall */
        } else if (e->info->s72 < 0)
            hit = func_06015310(e->info);
        switch (S16(e, 24)) {
        case 0:
            func_06036f58(e, 0, 0);
            break;
        case 4:
            if (r & 0x4000)
                func_06036d28(e, 1);
            break;
        /* throw: again if the enemy is near, else walk on */
        case 2:
        case 3:
            if (r & 0x4000) {
                if (func_060128ac(e->info->pos.x - e->f32->info->pos.x, e->info->pos.y - e->f32->info->pos.y, e->info->pos.z - e->f32->info->pos.z) <= 0xbdffff) {
                    func_0603683c(e, e->f32);
                    func_06036c94(e, 1);
                    func_06036d28(e, 2);
                } else
                    func_06036d28(e, 1);
            }
            /* the throw itself, if the enemy is in sight */
            if (r & 128) {
                if (!func_0602c7d8(e->info, e->f32->info))
                    break;
                func_06036c94(e, 1);
                func_06037480(e->info, e->f32->info, &v, &d, 0x2e0000, 4);
                func_06039b40(e->info->sect, &v, &d, func_0601282c(d.x, d.z), 0x370000, e, 73, 5);
            }
            break;
        /* walk; func_060371bc chooses what to do next */
        case 1:
            func_060371bc(e, hit, r, 0);
            break;
        /* steer round corners, looking once every 16 steps */
        case 5:
            if ((S16(e, 30) & 15) == (D_0606494c & 15) && func_06036d5c(e, 0, 0))
                func_06036d28(e, 1);
            break;
        /* on the ground it does not move and nothing bumps into it; at the last picture it is up again */
        case 6:
            if (e->info->f40 == 12)
                e->info->flags |= 32;
            if (r & 0x4000) {
                e->info->flags &= ~1;
                e->info->flags &= ~32;
                func_06036d28(e, 1);
            }
            break;
        }
        break;
    }
}
