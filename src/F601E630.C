#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
extern short D_06063e06[];
extern void func_0601e5c4();

/* make a light that flickers */
ent_t *func_0601e630(int sect)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_0601e5c4, 39, 1);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, 0, 167, e);
    if (e->info == 0)
        return 0;
    func_0602a9b4(e->info);
    func_0602a684(e, D_060b1540);
    e->info->pos.x = 0;
    e->info->pos.y = 0;
    e->info->pos.z = 0;
    e->f20 = (int)D_06063e06;
    e->f28 = 0;
    e->f32 = 0;
    *(int *)&e->path[0] = 0;
    return e;
}
