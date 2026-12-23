#include "ENT.H"
#include "SPAWN.H"
typedef struct { short a[13]; char lit, c27; } sect_t;     /* 28 bytes */
extern sect_t *D_060745b8;
extern int D_060b1540, D_060c2620;
extern unsigned short func_0601312c();
extern void func_0601833c(), func_0601358c(), func_0602a664(), func_06018288(), func_060182ec(), func_06036d28();

/* torch or flame: flickers, and shows only while it is near */
void func_06027cb8(ent_t *me, int msg, ent_t *who)
{
    ent_t *e = me;
    int r, t;

    switch (msg) {
    case 11:
        if (who == me) {
            if ((me->kind == 109 || me->kind == 110) && S16(me, 26))
                func_0601833c(me->info);
            func_0601358c(e->info);
        }
        break;
    case 5:
        if (S16(me, 26) == 0) {
            if (me->kind == 109 || me->kind == 110) {
                func_0602a664(me, D_060b1540);
                S8(me, 32) = 1;
                if (me->kind == 109)
                    func_06018288(me->info, 25, 25, 28);
                else if (me->kind == 110)
                    func_06018288(me->info, 14, 31, 31);
            } else {
                func_0602a664(me, D_060b1540);
                S8(me, 32) = 1;
            }
        }
        S16(e, 26) = 5;
        break;
    case 0:
        r = func_0601312c();
        switch (me->kind) {
        case 109:
            t = r & 6;
            func_060182ec(e->info, 25 - t, 25 - t, 28 - t);
            D_060745b8[e->info->sect].lit = !t;
            break;
        case 110:
            if (r & 1)
                e->f28++;
            else
                e->f28--;
            if (e->f28 > 11)
                e->f28 = 11;
            if (e->f28 < -2)
                e->f28 = -2;
            func_060182ec(e->info, e->f28 + 14, 31, 31);
            break;
        case 111:
        case 112:
        case 113:
            if (++e->f28 > 3) {
                if (++S16(e, 24) > 5)
                    S16(e, 24) = 0;
                func_06036d28(e, S16(e, 24));
                e->f28 = 0;
            }
            break;
        }
        if (S16(e, 26))
            S16(e, 26)--;
        else if (S8(e, 32)) {
            if (e->kind == 109 || e->kind == 110)
                func_0601833c(e->info);
            func_0602a664(me, D_060c2620);
            S8(e, 32) = 0;
        }
        break;
    }
}
