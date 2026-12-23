#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_06063fe4[], *D_060b0a20;
extern int D_06064b54;
extern void func_06037880(), func_06008b74();

/* make a camera; it starts on the list of things that are asleep */
ent_t *func_0603794c(parm_t *p)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_06037880, 254, 1);

    if (e == 0)
        return 0;
    if (D_060b0a20[254] == -2)
        D_060b0a20[254] = D_060b0a20[43];
    e->info = (info_t *)func_060134a4(p->sect, 0x50000, 0x10000, 0, D_060b0a20[254], 167, e);
    if (e->info == 0)
        return 0;
    func_06037850(e, p);
    e->info->sect = p->sect;
    e->f20 = (int)D_06063fe4;
    func_06036d28(e, 0);
    func_0602a684(e, D_060c2620);
    func_06008b74(e);
    e->info->f76 = func_06013018(p->ang);
    e->info->f80 = func_06013018((unsigned char)p->flags - 90) << 16;
    S32(e, 36) = 0;
    S32(e, 40) = p->ang;
    S32(e, 44) = D_06064b54;
    S32(e, 48) = (unsigned char)p->link << 15;
    switch ((unsigned char)p->link) {
    case 0:
        S16(e, 24) = 0;
        break;
    case 1:
        S16(e, 24) = 1;
        break;
    default:
        S16(e, 24) = 4;
        break;
    }
    return e;
}
