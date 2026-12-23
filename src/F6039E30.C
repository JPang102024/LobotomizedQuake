#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
extern short *D_060b0a20;
extern void func_06039c70(), func_06037850();

/* make a pad that throws the player */
ent_t *func_06039e30(int *src)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06039c70, 97, 1);

    func_0602a684(e, D_060c2620);
    e->info = (info_t *)func_060134a4(src[0], 0x280000, 0x10000, 0, 0, 0x400000a2, e);
    func_06037850(e, src);
    e->info->f76 = 0;
    e->info->f80 = 0;
    e->info->s70 = D_060b0a20[22];
    e->info->f40 = 0;
    e->info->f32 = func_06013018(e->info->f32);
    e->f60 = 0;
    return e;
}
