#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_06063e48[], *D_060b0a20, D_0606a068;
extern int D_06063e44;
extern ent_t *D_06069f98[50];
extern void func_06021544(), func_06021418();

/* make a fragment; there is room for 50 */
ent_t *func_060217bc(int sect, vec_t *pos, vec_t *vel, int arg, int ang)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06021544, 34, 4);
    int i;

    if (e == 0)
        return 0;
    if (D_06063e44 == 0)
        func_06021418();
    e->info = (info_t *)func_060134a4(sect, 0x40000, 0x10000, 0, D_060b0a20[34], 0x80087, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->s74 = D_0606a068;
    e->info->f36 = 10000;
    e->info->pos = *pos;
    e->info->vel = *vel;
    e->info->f32 = ang;
    e->f20 = (int)D_06063e48;
    e->f32 = 0;
    func_06036d28(e, 0);
    e->f28 = arg;
    for (i = 0; i < 50; i++)
        if (D_06069f98[i] == 0)
            break;
    D_06069f98[i] = e;
    return e;
}
