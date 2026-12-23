#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
#include "FIXED.H"
typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
extern hit_t D_06074cc0[];
extern int D_0606494c;
extern int func_06013018(), func_06015310(), func_0604b75c(), func_0604b710(), func_060128ac(), func_0601282c(), func_0602c7d8();
extern void func_0603695c(), func_0601833c(), func_0601358c(), func_060153a8(), func_0603eaf0(), func_06036cb8(), func_0602b9f4();
typedef struct { char pad[32]; int time; info_t *part[1]; int wave; ent_t *aim; int id, light; } mis_t;
#define PART(e, i) (((mis_t *)(e))->part[i])

static __inline__ int dist(vec_t *a, vec_t *b)
{
    return func_060128ac(a->x - b->x, a->y - b->y, a->z - b->z);
}

static __inline__ int angle(vec_t *a, vec_t *b)
{
    return func_0601282c(a->x - b->x, a->z - b->z);
}

/* the best monster to home in on: near, and about straight ahead */
static __inline__ ent_t *aim(ent_t *e)
{
    ent_t *o, *list, *best = 0;
    int d, a, bestd = 0x7fffffff;

    list = o = (ent_t *)D_060b1540;
    while (1) {
        if (!o) {
            if (list != (ent_t *)D_060b1540)
                break;
            list = o = (ent_t *)D_060c2620;
        } else if (o->type == 5 && o != (ent_t *)e->f28 && !(o->info->flags & 128)) {
            d = dist(&o->info->pos, &e->info->pos);
            if (d <= 0x3e80000) {
                a = func_06013018(angle(&o->info->pos, &e->info->pos) - e->info->f32);
                if (a < 0)
                    a = -a;
                if (a <= 0x5a0000) {
                    d = (d >> 2) + a;
                    if (o->kind != 89 && o->kind != 90 && d <= bestd && func_0602c7d8(e->info, o->info)) {
                        bestd = d;
                        best = o;
                    }
                }
            }
        }
        o = o->next;
    }
    return best;
}

/* homing missile */
void func_0601fe00(ent_t *me, int msg, ent_t *who)
{
    ent_t *e = me;
    vec_t v;
    int r, i, c, s, t, y, h;
    ent_t *o;

    switch (msg) {
    case 1: case 2: case 3: case 4: case 6: case 7: case 8: case 9: case 10:
        break;
    case 5:
        func_0603695c(e);
        e->info->f76 = func_06013018(e->info->f32);
        e->info->f80 = func_06013018(e->info->f80 + 0xa0000);
        break;
    case 11:
        if (who == (ent_t *)S32(e, 44))
            S32(e, 44) = 0;
        if (who != me)
            break;
        if (S32(e, 52))
            func_0601833c(e->info);
        func_0601358c(e->info);
        for (i = 0; i < 1; i++)
            func_0601358c(PART(e, i));
        break;
    case 0:
        ((mis_t *)e)->time++;
        for (i = 0; i >= 1; i--)
            func_060153a8(PART(e, i), PART(e, i - 1)->sect, PART(e, i - 1));
        func_060153a8(PART(e, 0), e->info->sect, e->info);
        r = func_06015310(e->info);
        if (e->kind == 76 && (func_0601312c() & 3) == 3) {
            v = e->info->pos;
            v.z -= 0x50000;
            func_0603eaf0(e->info, e->info->sect);
        }
        c = func_0604b75c(e->info->f32);
        s = func_0604b710(e->info->f32);
        e->info->vel.x = c << 3;
        e->info->vel.z = s << 3;
        t = func_0604b75c(((mis_t *)e)->wave);
        ((mis_t *)e)->wave += 0x140000;
        if (((mis_t *)e)->wave > 0xb40000)
            ((mis_t *)e)->wave -= 0x1680000;
        e->info->vel.x += FIXED_MUL(s, t) * 2;
        e->info->vel.z += FIXED_MUL(-c, t) * 2;
        switch (S16(e, 24)) {
        case 1:
            if (!S32(e, 44) || (((ent_t *)S32(e, 44))->info->flags & 128)) {
                func_06036d28(e, 0);
                break;
            }
            func_06036cb8(e, S32(e, 44), 0xa0000, e->kind == 76 ? 0x40000 : 0x80000);
            y = ((ent_t *)S32(e, 44))->info->pos.y;
            if (e->info->pos.y < y - 0x140000)
                e->info->vel.y = 0x40000;
            else if (e->info->pos.y > y + 0x140000)
                e->info->vel.y = -0x40000;
            else
                e->info->vel.y = 0;
            break;
        case 0:
            if (((mis_t *)e)->time <= 9)
                break;
            if ((S32(e, 48) & 3) != (D_0606494c & 3))
                break;
            o = aim(e);
            if (o) {
                S32(e, 44) = (int)o;
                func_06036d28(e, 1);
            }
            break;
        }
        h = r & 0xc0000;
        if (h) {
            if (h == 0x80000 && D_06074cc0[r & 0xffff].ent == (ent_t *)e->f28)
                break;
            func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y + 0xa0000, e->info->pos.z, 36, 80000, 0x9685, 0);
            if (e->kind == 76)
                func_0602b9f4(e, e->f28, e->info, e->info->sect, 70, 0, 0);
            else
                func_0602b9f4(e, e->f28, e->info, e->info->sect, 100, 0, 0);
            func_0602a810(me);
        }
        break;
    }
}
