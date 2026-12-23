#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
extern short D_0606402a[];
extern int D_06064950;
extern void func_0602800c(), func_06036d28();

/* make the small spawn that waits and bursts */
ent_t *func_06028180(int sect)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_0602800c, 81, 5);

    func_0602a684(e, D_060b1540);
    e->info = (info_t *)func_060134a4(sect, 0x100000, 0x10000, 0, 0, 32, e);
    func_0602a9b4(e->info);
    e->f20 = (int)D_0606402a;
    e->f56 = 0;
    ((short *)&e->f28)[0] = 60;
    e->f32 = 0;
    ((short *)&e->f28)[1] = D_06064950++;
    func_06036d28(e, 0);
    return e;
}
