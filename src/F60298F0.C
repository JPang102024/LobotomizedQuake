#include "ENT.H"
extern unsigned short func_0601312c();
extern int D_060b1540;
extern short D_0606403c[];
extern char D_06074aae;
extern short func_0602a944();
extern void func_06029804(), func_06036d28(), func_0602a684();
typedef struct { char pad[16]; info_t *info; int f20; short s24, s26, s28; } item_t;

/* make that */
item_t *func_060298f0(int sect)
{
    item_t *e = (item_t *)func_0602a7a0(func_06029804, 68, 1);

    info_t *i;

    func_0602a684(e, D_060b1540);
    i = (info_t *)func_060134a4(sect, 0x300000, 0x10000, 0, 0, 39, e);
    e->info = i;
    e->info->pos.x = func_0602a944() << 16;
    e->info->pos.y = func_0602a944() << 16;
    e->info->pos.z = func_0602a944() << 16;
    func_0602a944();
    if (e->s26 < 0)
        e->s26 = D_06074aae;
    e->f20 = (int)D_0606403c;
    e->s28 = 0;
    func_06036d28(e, 0);
    return e;
}
