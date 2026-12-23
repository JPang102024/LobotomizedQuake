#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_06063e24[], *D_060b0a20;
extern int D_060c2624;
extern ent_t *func_0602a7a0();
extern info_t *func_060134a4();
extern void func_0601fe00(), func_0601358c(), func_06018288();
#define PART(e, i) (((info_t **)((char *)(e) + 36))[i])

/* missile with its trail */
ent_t *func_060201fc(int sect, int x, int y, int z, int ang, int rise, int a, int kind, int light)
{
    ent_t *e = func_0602a7a0(func_0601fe00, kind, 4);
    int i;

    if (!e)
        return 0;
    e->info = func_060134a4(sect, 0x100000, 0x10000, 0, 0, 0x2000007, e);
    if (!e->info)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos.x = x;
    e->info->pos.y = y;
    e->info->pos.z = z;
    e->info->f36 = 40000;
    e->f20 = (int)D_06063e24;
    e->info->f32 = ang;
    e->info->vel.y = rise;
    e->info->f80 = 0;
    e->info->s74 = 16;
    func_06036d28(e, 0);
    for (i = 0; i < 1; i++) {
        PART(e, i) = func_060134a4(sect, 0x100000, 0x10000, 0, D_060b0a20[kind] + 8, 167, 0);
        if (!PART(e, i)) {
            for (i--; i >= 0; i--)
                func_0601358c(PART(e, i));
            func_0601358c(e->info);
            func_0602a684(e, D_060c2624);
            return 0;
        }
        PART(e, i)->pos.x = x;
        PART(e, i)->pos.y = y;
        PART(e, i)->pos.z = z;
        PART(e, i)->f36 = 40000 - i * 5000;
    }
    S32(e, 40) = 0;
    e->f28 = a;
    S32(e, 32) = 0;
    S32(e, 44) = 0;
    S32(e, 48) = D_06064950++;
    S32(e, 52) = light;
    if (light) {
        func_06018288(e->info, 25, 31, 25);
    }
    return e;
}
