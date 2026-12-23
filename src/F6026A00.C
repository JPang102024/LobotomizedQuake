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

extern short *D_060b0a20;
typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
extern hit_t D_06074cc0[];

/* throw a piece of something */
static __inline__ void gib(int sect, vec_t *p, int pic, int n)
{
    func_0601f00c(sect, p, pic, n, 0);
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

/* Shambler: throws lightning, and claws at whoever is near.
   What e + 24 says it is doing: 0 waiting, 1 walking, 2, 8 and 9 three ways to claw, 3 lightning,
   4 hurt, 5 following a path, 6 dying, 7 dead. */
void func_06026a00(ent_t *me, int msg, int a, ent_t *b)
{
    ent_t *e = me;
    int hit = 0, r = 0;

    switch (msg) {
    /* hurt */
    case 10:
        hit = func_06036a34(e, a, b, -60);
        /* killed: lie there for 10 seconds */
        if (hit == 1 && S16(e, 24) != 6 && S16(e, 24) != 7) {
            func_06036d28(e, 6);
            func_06036c94(e, 5);
            tell(e);
            S16(e, 74) = 300;
            func_06036ac8(e);
        /* hit so hard that it bursts */
        } else if (hit == 2) {
            func_0601f14c(e, 10);
            tell(e);
            func_0602a810(me);
        /* only hurt: one time in eight it stops for it */
        } else if (S16(e, 24) != 6 && S16(e, 24) != 7 && (func_0601312c() & 7) == 7) {
            func_06036d28(e, 4);
            func_06036c94(e, 4);
            e->info->vel.x = 0;
            e->info->vel.z = 0;
        }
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
        /* waiting, but in the air: let it fall */
        } else if (e->info->s72 < 0)
            hit = func_06015310(e->info);
        switch (S16(e, 24)) {
        case 0:
            func_06036f58(e, 2, 0);
            break;
        case 4:
            if (r & 0x4000)
                func_06036d28(e, 1);
            break;
        case 2:
        case 8:
        case 9:
            e->info->vel.x = 0;
            e->info->vel.z = 0;
            /* the blow: 20 to 51 harm within about 190 units */
            if (r & 128) {
                int n;

                if (func_060368b8(e->info, e->f32->info) > 0xbdffff)
                    break;
                func_0603683c(e, e->f32);
                func_06036c94(e, 3);
                gib(e->info->sect, &e->info->pos, D_060b0a20[266], 0);
                n = func_0601312c();
                func_0602a7c4(e->f32, 10, (n & 31) + 20, e);
            } else if (r & 0x4000)
                func_06036d28(e, 1);
            break;
        /* lightning */
        case 3:
            if (r & 0x4000)
                func_06036d28(e, 1);
            /* the bolt: find what is in the way, draw it to there, and 10 harm if it is someone */
            if (r & 128) {
                {
                vec_t p, d, v;
                int s;

                *(vec_t *)&e->f60 = e->f32->info->pos;
                func_0603683c(e, e->f32);
                func_06013054(-func_06013018(e->info->f76), func_06036734(e->info, e->f32->info), &d);
                r = func_0602c500(e->info, &d, e->info, e->info->sect, &p, &s);
                v = e->info->pos;
                v.y += 0x190000;
                p.y += -40 << 16;
                func_06036c94(e, 2);
                S32(e, 56) = func_0603a714(e->f32->info->sect, &p, &v);
                if (r & 0x80000) {
                    if (!D_06074cc0[r & 0xffff].ent)
                        break;
                    func_0602a7c4(D_06074cc0[r & 0xffff].ent, 10, 10, e);
                }
                }
            }
            break;
        /* walk; func_060371bc chooses what to do next */
        case 1:
            func_060371bc(e, hit, r, 2);
            /* choose one of the three ways to claw */
            if (S16(e, 24) == 2) {
                if (func_0601312c() & 1)
                    func_06036d28(e, 8);
                else if (func_0601312c() & 1)
                    func_06036d28(e, 9);
            }
            if (S16(e, 24) == 3) {
                func_0603683c(e, e->f32);
                *(vec_t *)&e->f60 = e->f32->info->pos;
            }
            break;
        /* steer round corners, looking once every 16 steps */
        case 5:
            if ((S16(e, 30) & 15) == (D_0606494c & 15) && func_06036d5c(e, 0, 2))
                func_06036d28(e, 1);
            break;
        /* fall down */
        case 6:
            if (r & 0x4000) {
                func_06036d28(e, 7);
                func_0603695c(e);
                e->info->flags |= 7;
            }
            break;
        /* lie there, then disappear */
        case 7:
            if (hit & 0x20000)
                e->info->flags |= 32;
            if (S16(e, 74))
                S16(e, 74)--;
            else
                puff(me);
            break;
        }
        break;
    }
}
