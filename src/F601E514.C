#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
extern short D_06063e04[];
extern int D_06074c80;
extern void D_0601e4f8();

/* make the player in a sector; start = read the place from the level's list */
ent_t *func_0601e514(int sect, int start)
{
    ent_t *e = (ent_t *)func_0602a7a0(D_0601e4f8, 13, 5);

    func_0602a684(e, D_060c2620);
    e->info = (info_t *)func_060134a4(sect, 0x2c0000, 0xe666, 0x5000, -1, 0x1000, e);
    if (start) {
        func_0602a9b4(e->info);
        e->info->f32 = func_06013018(e->info->f32);
        D_06074c80 = func_06013018(e->info->f32);
    }
    *(short *)&e->f28 = 700;
    e->f20 = (int)D_06063e04;
    *(short *)&e->f24 = 0;
    return e;
}
