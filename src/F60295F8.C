#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_06064034[], *D_060b0a20;
extern int abs(int);
extern void func_06029594(), func_0601358c();

/* make those; n = how far they rise */
ent_t *func_060295f8(int sect, vec_t *pos, int n)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06029594, 78, 1);

    D_060b0a20[78] = D_060b0a20[79];
    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, 0, 39, e);
    if (e->info == 0)
        return 0;
    e->info->f36 = func_0601312c() + 30000;
    func_0602a684(e, D_060b1540);
    e->info->pos = *pos;
    e->f20 = (int)D_06064034;
    func_06036d28(e, 0);
    e->f28 = abs(n);
    return e;
}

/* bit that rises, faster and faster, and gets smaller until it is gone */
void func_060296c8(ent_t *e, int msg, ent_t *who)
{
    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == e)
            func_0601358c(e->info);
        break;
    case 0:
        e->info->pos.x += e->info->vel.x;
        e->info->pos.y += e->info->vel.y;
        e->info->pos.z += e->info->vel.z;
        e->info->vel.y += 0xa000;
        e->info->f36 -= 600;
        if (e->info->f36 < 0) {
            e->info->f36 = 1;
            func_0602a810(e);
        }
        break;
    }
}
