#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "FIXED.H"
typedef struct { char pad[16]; info_t *info; int f20; short state, s26; int f28, f32, ang, base, t, len; } swing_t;
extern int D_06064b54;
extern void func_0601358c();

/* swinging object */
void func_06037880(ent_t *me, int msg, ent_t *who)
{
    swing_t *e = (swing_t *)me;
    int q, a, x;

    switch (msg) {
    case 0:
        switch (e->state) {
        case 0:
            break;
        case 1:
            e->info->f76 = func_06013018(e->info->f76 - D_06064b54);
            break;
        default:
            if (e->t <= 0) {
                e->state = ~e->state & 6;
                e->t = D_06064b54;
            }
            x = e->ang;
            if (e->state == 2)
                a = x + e->t;
            else
                a = x - e->t;
            e->ang = a;
            q = func_0604c5c4(a < 0 ? -a : a, e->len);
            e->t = FIXED_MUL(D_06064b54, func_06012d04(0x10000 - FIXED_MUL(q, q), 16));
            e->info->f76 = func_06013018(e->base + e->ang);
            break;
        }
        break;
    case 11:
        if (who == me)
            func_0601358c(me->info);
        break;
    }
}
