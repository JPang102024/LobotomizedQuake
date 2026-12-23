#include "ENT.H"
#include "SPAWN.H"
extern void func_0601358c(), func_0602a7c4();

/* button or trigger brush */
void func_06039ed8(ent_t *me, int msg, ent_t *who)
{
    ent_t *e = me;
    vec_t v;

    switch (msg) {
    case 11:
        if (who == me)
            func_0601358c(e->info);
        break;
    case 12:
        if ((S32(e, 100) & 2) && S32(e, 92) == (int)who && S16(e, 24) != 2) {
            S16(e, 24) = (S32(e, 100) & 1) ? 2 : 1;
            S32(e, 64) = 100;
        }
        break;
    case 20:
        if (S16(e, 24) == 0 || ((S32(e, 100) & 8) && S32(e, 64) == 0)) {
            func_0602a7c4(who, 20, S32(e, 100), e);
            break;
        }
        if ((S32(e, 100) & 1) && S16(e, 24) == 1 && S32(e, 60) == 0) {
            func_0602a7c4(who, 20, S32(e, 100), e);
            S32(e, 60) = 100;
            S16(e, 24) = 2;
        } else if (S32(e, 60) == 0 && S16(e, 24)) {
            v.x = S32(e, 36) * 2;
            v.y = S32(e, 40) * 2;
            v.z = S32(e, 44) * 2;
            func_0602a7c4(who, 20, S32(e, 100), S32(e, 28));
            S32(e, 60) = 100;
            S16(e, 24) = 1;
        }
        break;
    case 0:
        if (S32(e, 60))
            S32(e, 60)--;
        if (S32(e, 64))
            S32(e, 64)--;
        break;
    }
}
