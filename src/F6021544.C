#include "ENT.H"
#include "SPAWN.H"
typedef struct { int id; char pad[36]; int value; } ref_t;
typedef struct { char pad[10]; short flags; char pad2[24]; ref_t *ref; } wall_t;   /* 40 bytes */
typedef struct { char pad[56]; ent_t *ent; char pad2[24]; } hit_t;
extern wall_t *D_0607459c;
extern hit_t D_06074cc0[];
extern ent_t *D_06069f98[50];
extern short D_0606a068[];
extern int D_0606494c, D_06074c50;
extern int func_0604c584();
extern void func_0601358c(), func_0603695c(), func_06036d28(), func_0602a7c4(), func_0602a810();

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

/* thrown fragment: slows, falls and hurts what it hits */
void func_06021544(ent_t *me, int msg, ent_t *who)
{
    ent_t *e = me;
    int i, r;

    switch (msg) {
    case 11:
        if (who == me) {
            func_0601358c(me->info);
            for (i = 0; i < 50; i++)
                if (D_06069f98[i] == e)
                    break;
            D_06069f98[i] = 0;
        }
        break;
    case 5:
        func_0603695c(me);
        me->info->s74 = D_0606a068[S32(me, 32)];
        break;
    case 0:
        if (++S32(me, 32) == 2)
            me->info->flags &= ~128;
        if (S32(me, 32) > 1)
            me->info->f36 += 5000 - (S32(me, 32) - 2) * 100;
        if (S32(me, 32) == 7) {
            func_06036d28(me, 1);
            me->info->f40 = D_0606494c & 1;
        }
        r = func_06015310(me->info);
        if ((r & 0x80000) && D_06074cc0[r & 0xffff].ent != (ent_t *)me->f28) {
            me->info->pos.x += (func_0604c584() & 0xfffff) - 0x80000;
            me->info->pos.y += (func_0604c584() & 0xfffff) - 0x80000;
            me->info->pos.z += (func_0604c584() & 0xfffff) - 0x80000;
            func_0602a7c4(D_06074cc0[r & 0xffff].ent, 10, D_06074c50 ? 8 : 4, me);
            me->info->flags &= ~128;
            func_06028290(me->info->sect, me->info->pos.x, me->info->pos.y, me->info->pos.z, 35, 40000, 0, 0);
            func_0602a810(me);
        } else if (r & 0x70000) {
            if (!key(r)) {
                e->info->flags &= ~128;
                e->info->pos.x += (func_0604c584() & 0xfffff) - 0x80000;
                e->info->pos.y += (func_0604c584() & 0xfffff) - 0x80000;
                e->info->pos.z += (func_0604c584() & 0xfffff) - 0x80000;
                func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y + 0x100000, e->info->pos.z, 35, 40000, 0, 0);
                func_0602a810(me);
            } else
                func_0602a810(me);
        } else if (S32(e, 32) > 20)
            func_0602a810(me);
        break;
    }
}
