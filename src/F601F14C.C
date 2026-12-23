#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern short D_060b1270[], *D_060b0a20;
extern void func_0601e044(), func_0601f00c();

#define GIB(e, pic, kind) func_0601f00c((e)->info->sect, (e)->info, pic, (e)->info->s72 != -1, kind)

/* throw gibs */
void func_0601f14c(ent_t *e, int n)
{
    int pic;

    func_0601e044(e, e->info, D_060b1270[266]);
    pic = D_060b0a20[e->kind] + n;
    GIB(e, pic, 0);
    pic = D_060b0a20[266];
    GIB(e, pic, 0);
    GIB(e, pic + 1, 1);
    GIB(e, pic + 2, 0);
}
