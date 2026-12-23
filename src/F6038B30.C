#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
typedef struct { ent_t *ent; short x, y, z, pad[9]; } sect_t;   /* 28 bytes */
extern sect_t *D_060745b8;
extern short D_06064ba4[], *D_060b0a0c;
extern int D_06064b74[];
extern ent_t *D_06074a2c;
extern int func_06036a34(), func_06013018();
extern void func_06038aa0(), func_0601358c(), func_06037798(), func_0602b9f4();

/* trigger, set up from the parameter stream */
ent_t *func_06038b30(void)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06038aa0, 92, 2);

    func_0602a684(e, D_060c2620);
    S16(e, 16) = func_0602a944();
    S32(e, 24) = func_0602a944();
    S32(e, 28) = func_0602a944();
    S16(e, 18) = 0;
    D_060745b8[S16(e, 16)].ent = e;
    return e;
}

static const char odds[] = { 20, 20, 10, 10, 3, 3, 5, 3, 3, 0 };

/* box that breaks open when it is shot, or burns out */
void func_06038bb4(ent_t *me, int msg, ent_t *who, int dmg)
{
    ent_t *e = me;
    vec_t v, d;
    int i, n, a, j, k;

    switch (msg) {
    case 11:
        if (who == me)
            func_0601358c(me->info);
        break;
    case 0:
        func_06014e10(me->info);
        if (S16(me, 28) > 0)
            break;
        if (me->f56++ <= 14)
            break;
        func_06028290(me->info->sect, me->info->pos.x, me->info->pos.y + 0x1e0000, me->info->pos.z, 36, 0x20000, 0, 0);
        func_06037798(me->info->sect);
        func_0602b9f4(me, me, me->info, me->info->sect, 200, 0, 0);
        func_0602a810(me);
        break;
    case 10:
        if (!func_06036a34(me, who, dmg, 0))
            break;
        if (me->kind == 89 || me->kind == 90)
            break;
        a = (unsigned short)(func_0601312c() % 100);
        for (i = 0; i < 10; i++) {
            a -= odds[i];
            if (a <= 0)
                break;
        }
        if (e->f60)
            i = 9;
        v.x = e->info->pos.x;
        v.y = e->info->pos.y + 0x1e0000;
        v.z = e->info->pos.z;
        if (i < 10 && D_06064ba4[i] != -1) {
            switch (i) {
            case 4:
                d.x = (func_0604c584() & 0xfffff) - 0x80000;
                d.z = (func_0604c584() & 0xfffff) - 0x80000;
                d.y = (func_0604c584() & 0x7ffff) + 0xa0000;
                func_06021be0(e->info->sect, &v, &d, 0);
                break;
            case 5:
                k = 0;
                for (n = 0; n < 5; n++) {
                    func_060201fc(e->info->sect, v.x, v.y, v.z, k, 0x20000, D_06074a2c, 42, 0);
                    k = func_06013018(k + 0x480000);
                }
                break;
            case 6:
                break;
            }
        }
        func_0601e784(e->info->sect, e->info->pos.x, e->info->pos.y + 0x1e0000, e->info->pos.z, D_06064b74, 0x1000);
        func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y + 0x1e0000, e->info->pos.z, 40, 0x20000, 0, 0);
        n = D_060b0a0c[e->info->s70 + 1] - D_060b0a0c[e->info->s70];
        for (j = 1; j < n; j++) {
            if (e->kind == 156)
                func_0601f34c(e->info->sect, e->info, e->info->s70, j, 1);
            else
                func_0601f34c(e->info->sect, e->info, e->info->s70, j, 0);
        }
        func_0602a810(me);
        break;
    }
}
