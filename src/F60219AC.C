#include "ENT.H"
#include "MKENT.H"
typedef struct { int id; char pad[36]; int value; } ref_t;
typedef struct { char pad[10]; short flags; char pad2[24]; ref_t *ref; } wall_t;   /* 40 bytes */
typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
extern wall_t *D_0607459c;
extern hit_t D_06074cc0[];
extern int D_06063e4c[];
extern short D_06063e06[];
extern void func_0601358c(), func_0603695c(), func_060218dc(), func_06037798(), func_0602b9f4(), func_0601e6c8(), func_06018288();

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

/* rocket: flies until it hits something, then explodes */
void func_060219ac(ent_t *me, int msg, ent_t *who)
{
    ent_t *e = me;
    int r;

    switch (msg) {
    case 11:
        if (who == me)
            func_0601358c(me->info);
        break;
    case 5:
        func_0603695c(me);
        break;
    case 0:
        func_06014e10(me->info);
        r = func_06015310(me->info);
        if (!r)
            break;
        if (r & 0x80000) {
            if (D_06074cc0[r & 0xffff].ent == (ent_t *)me->f28 && !(r & 0x40000))
                break;
        } else {
            if (key(r)) {
                func_0602a810(me);
                break;
            }
            if ((r & 0x70000) && (D_0607459c[r & 0xffff].flags & 0x8000))
                func_06037798(func_06013218(r & 0xffff));
        }
        func_060218dc(e);
        glow(e->info->sect, e->info->pos.x, e->info->pos.y + 0x1e0000, e->info->pos.z, D_06063e4c, 4096);
        func_0602b9f4(e, e->f28, e->info, e->info->sect, 180, 0, 0);
        func_0602a810(me);
        break;
    }
}
