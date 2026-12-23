#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
extern short D_06063fe0[];
extern void func_06027168(), func_06036d28();

/* make those (kind 228) */
ent_t *func_060271c0(int sect, int x, int y, int z)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06027168, 228, 1);

    if (e == 0)
        return 0;
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, 0, 39, e);
    if (e->info == 0)
        return 0;
    func_0602a684(e, D_060b1540);
    e->info->pos.x = x;
    e->info->pos.y = y;
    e->info->pos.z = z;
    e->f20 = (int)D_06063fe0;
    func_06036d28(e, 0);
    return e;
}
