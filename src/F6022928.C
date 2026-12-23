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

typedef struct { short a[8], flags, pad[5]; } sect_t;     /* 28 bytes */
extern sect_t *D_060745b8;
extern short *D_060b0a20;
typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
extern hit_t D_06074cc0[];

static __inline__ void gib(int sect, vec_t *p, int pic, int n)
{
    func_0601f00c(sect, p, pic, n, 0);
}

static __inline__ void explode(vec_t *p, int sect)
{
    func_0603e818(p, sect);
    func_0601e784(sect, p->x, p->y, p->z, D_06063dd0, 0x3000);
    func_0601e044(0, p, D_060b1270[164]);
}

/* a monster that waits out of sight comes out when its number is called */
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

static __inline__ void puff(ent_t *e)
{
    vec_t v;

    v = e->info->pos;
    v.y -= e->info->radius >> 1;
    func_0602a810(e);
    func_0603e818(&v, e->info->sect);
}

/* fiend: jumps at the player, and claws at whoever is near */
void func_06022928(ent_t *me, int msg, int a, ent_t *b)
{
    ent_t *e = me;
    int hit = 0, r = 0;

    switch (msg) {
    case 10:
        hit = func_06036a34(e, a, b, -80);
        if (hit == 1) {
            if (S16(e, 24) == 6 || S16(e, 24) == 7)
                break;
            func_06036d28(e, 6);
            func_06036c94(e, 5);
            tell(e);
            S16(e, 62) = 300;
            func_06036ac8(e);
            e->info->vel.x = 0;
            e->info->vel.z = 0;
        } else if (hit == 2) {
            func_0601f14c(e, 8);
            tell(e);
            func_0602a810(me);
            break;
        } else {
            if (S16(e, 24) == 6 || S16(e, 24) == 7)
                break;
            if (S16(e, 24) == 3)
                break;
            if ((func_0601312c() & 3) != 3)
                break;
            func_06036d28(e, 4);
            func_06036c94(e, 4);
            e->info->vel.x = 0;
            e->info->vel.z = 0;
        }
        break;
    case 25:
        if (a == (int)e->f32)
            e->f32 = 0;
        break;
    case 11:
        func_06036b00(e, a);
        break;
    case 12:
        wake(e, a);
        break;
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
    case 0:
        if (S16(e, 24)) {
            hit = func_06015310(e->info);
            r = func_06014e10(e->info);
            if (!e->f32 && S16(e, 24) != 6 && S16(e, 24) != 7)
                func_06036d28(e, 0);
        }
        switch (S16(e, 24)) {
        case 0:
            func_06036f58(e, 3, 0);
            break;
        case 4:
            if (r & 0x4000)
                func_06036d28(e, 1);
            break;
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
            if (r & 128) {
                if (func_060128ac(e->info->pos.x - e->f32->info->pos.x, e->info->pos.y - e->f32->info->pos.y, e->info->pos.z - e->f32->info->pos.z) > 0xbdffff)
                    break;
                gib(e->info->sect, &e->info->pos, D_060b0a20[266], 0);
                func_06036c94(e, 1);
                if (S16(e, 24) == 3)
                    func_0602a7c4(e->f32, 10, (func_0601312c() & 7) + 30, e);
                else
                    func_0602a7c4(e->f32, 10, (func_0601312c() & 3) + 11, e);
            }
            break;
        case 1:
            func_060371bc(e, hit, r, 3);
            if (S16(e, 24) != 3)
                break;
            {
                int d;

                func_06036c94(e, 2);
                d = e->f32->info->pos.x - e->info->pos.x;
                e->info->vel.x = (d >> 5) + (d >> 6);
                d = e->f32->info->pos.z - e->info->pos.z;
                e->info->vel.z = (d >> 5) + (d >> 6);
                e->info->vel.y = 0xa0000;
            }
            break;
        case 5:
            if ((S16(e, 30) & 15) == (D_0606494c & 15) && func_06036d5c(e, 0, 3))
                func_06036d28(e, 1);
            break;
        case 6:
            if (r & 0x4000) {
                func_06036d28(e, 7);
                func_0603695c(e);
                e->info->flags |= 7;
            }
            break;
        case 7:
            if (hit & 0x20000)
                e->info->flags |= 32;
            if (S16(e, 62))
                S16(e, 62)--;
            else
                puff(me);
            break;
        }
        if ((e->info->flags & 16) && (D_060745b8[e->info->sect].flags & 1) && S16(e, 24) != 6 && S16(e, 24) != 7) {
            func_0600ead8();
            func_06036d28(e, 6);
            tell(e);
            S16(e, 62) = 300;
            func_06036ac8(e);
        }
        break;
    }
}
