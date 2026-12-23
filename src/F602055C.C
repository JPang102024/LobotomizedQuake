#include "ENT.H"
#include "SPAWN.H"
extern int D_060b1540;
extern short D_06063e28[], *D_060b0a20;
extern ent_t *func_0602a7a0();
extern info_t *func_060134a4();
extern void func_06020390(), func_0602a684();
#define PART(e, i) (((info_t **)((char *)(e) + 36))[i])
#define RGB(r, g, b) (0x8000 | ((b) << 10) | ((g) << 5) | (r))

/* bolt from a point, with five fading images behind it */
ent_t *func_0602055c(int sect, vec_t *pos, int a, int b, int red)
{
    ent_t *e = func_0602a7a0(func_06020390, 83, 4);
    int i;

    if (!e)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info = func_060134a4(sect, 0x100000, 0x10000, 0, D_060b0a20[28], 0x20007, e);
    if (!e->info)
        return 0;
    e->info->pos = *pos;
    e->info->f32 = pos->x;
    e->info->f36 = pos->y;
    e->info->f40 = pos->z;
    *(unsigned short *)&e->info->s74 = 0xffff;
    for (i = 0; i < 5; i++) {
        PART(e, i) = func_060134a4(sect, 0x100000, 0x10000, 0, D_060b0a20[28], 0x200a7, 0);
        PART(e, i)->pos = *pos;
        PART(e, i)->f32 = pos->x;
        PART(e, i)->f36 = pos->y;
        PART(e, i)->f40 = pos->z;
        PART(e, i)->s74 = red ? RGB(31 - i * 4, 16 - i, 16 - i) : RGB(31 - i * 4, 31 - i * 4, 31 - i * 4);
    }
    PART(e, 0)->flags &= ~128;
    e->f28 = a;
    S32(e, 60) = b;
    S32(e, 64) = D_06064950++;
    S32(e, 68) = red;
    S32(e, 32) = 0;
    e->f20 = (int)D_06063e28;
    return e;
}
