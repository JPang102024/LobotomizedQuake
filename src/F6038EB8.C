#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_06064b72[];
extern int D_06064950;
extern void D_06038bb4(), func_06014ea4();

/* make a box that breaks open; kinds 89 and 90 burn */
ent_t *func_06038eb8(int sect, int size)
{
    typedef struct { char pad[16]; info_t *info; int f20, f24; short time, id; int f32, pad2[5], f56, f60; } it_t;
    it_t *e = (it_t *)func_0602a7a0(D_06038bb4, size, 5);

    if (size == 89 || size == 90) {
        func_0602a684(e, D_060b1540);
        e->time = 45;
    } else {
        func_0602a684(e, D_060c2620);
        e->time = 30;
    }
    e->info = (info_t *)func_060134a4(sect, 0x200000, 0x10000, 0, 0, 32, e);
    func_0602a9b4(e->info);
    e->f20 = (int)D_06064b72;
    e->f32 = 0;
    e->id = D_06064950++;
    e->f56 = 0;
    e->f60 = 0;
    func_06036d28(e, 0);
    if (size == 89 || size == 90)
        func_06014ea4(e->info);
    return (ent_t *)e;
}
