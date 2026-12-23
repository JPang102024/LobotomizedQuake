#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
typedef struct { int id; char pad[36]; int value; } ref_t;
typedef struct { char pad[10]; short flags; char pad2[24]; ref_t *ref; } wall_t;   /* 40 bytes */
typedef struct { char pad[56]; ent_t *ent; int flags; char pad2[20]; } hit_t;
extern wall_t *D_0607459c;
extern hit_t D_06074cc0[];
extern ent_t *D_06074a2c;
extern void func_0601358c(), func_0601833c(), func_0601e044(), func_0602a7c4(), func_0603ea50(), func_0603ec44(), func_0603ece4();
extern void func_0603e5f4(vec_t *, int, vec_t *, int, char, char, char, char, char, char);

/* what the thing that was hit gives: 1 for a wall, a value for some objects */
static __inline__ int key(int h)
{
    wall_t *o;
    ref_t *r;

    if (h & 0x70000) {
        o = &D_0607459c[h & 0xffff];
        r = o->ref;
        if (o->flags & 64)
            return 1;
        if (r && r->id == 0xa40002)
            return r->value;
    }
    return 0;
}

/* flying shot */
void func_0601e9c4(ent_t *me, int msg, ent_t *who)
{
    ent_t *e = me;
    vec_t z, p, d;
    int r, i;
    hit_t *h;

    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == me) {
            if (me->kind == 75 || me->kind == 14 || me->kind == 77 || S8(me, 40) == 2)
                func_0601833c(e->info);
            func_0601358c(e->info);
        }
        break;
    case 0:
        r = func_06015310(me->info);
        S32(me, 44)--;
        if (me->kind == 75 && (func_0601312c() & 1))
            func_0603ec44(me->info, &me->info->vel, me->info->sect);
        if (e->kind == 14 && (func_0601312c() & 1))
            func_0603ece4(e->info, &e->info->vel, e->info->sect);
        if (S8(e, 40) == 2) {
            z.x = z.y = z.z = 0;
            p = e->info->pos;
            d.x = e->info->vel.x >> 3;
            d.y = e->info->vel.y >> 3;
            d.z = e->info->vel.z >> 3;
            for (i = 0; i < 8; i++) {
                func_0603e5f4(&p, e->info->sect, &z, 5, -1, -64, 0, -1, 0, 0);
                p.x -= d.x;
                p.y -= d.y;
                p.z -= d.z;
            }
        }
        if (!r)
            break;
        if ((r & 0x80000) && D_06074cc0[r & 0xffff].ent != (ent_t *)e->f28 && !(D_06074cc0[r & 0xffff].flags & 0x40000000)) {
            func_0602a7c4(D_06074cc0[r & 0xffff].ent, 10, S16(e, 36), e);
            if (D_06074cc0[r & 0xffff].ent != D_06074a2c)
                func_0603ea50(e->info, e->info->sect, 2, 4);
            func_0602a810(me);
            break;
        }
        if (key(r)) {
            func_0602a810(me);
            break;
        }
        if (r & 0x70000) {
            if (S8(e, 40))
                func_0601833c(e->info);
            func_0603ea50(e->info, e->info->sect, 1, 4);
            if (e->kind == 18) {
                if (!(func_0601312c() & 7))
                    func_0601e044(e, e->info, D_060b0a40[0] + 20 + (func_0601312c() & 1));
                else
                    func_0601e044(e, e->info, D_060b0a40[0] + 19);
            }
            if (e->kind == 18 && (r & 0x70000) && (ent_t *)e->f28 == D_06074a2c) {
                if (D_0607459c[r & 0xffff].ref)
                    func_0602a7c4(D_0607459c[r & 0xffff].ref, 2, e->info, 0);
            }
        }
        if (r & 0x70000)
            func_0602a810(me);
        break;
    }
}
