#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SCSP.H"
extern void func_0601df64(), func_0601dbd8();
extern short D_060b1270[];

/* an explosion at e; under water a dull one with bubbles */
void func_060218dc(ent_t *e)
{
    short regs[14];
    int vol, pan;
    int u;

    if (e->info->flags & 16) {
        func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y + 0x1e0000, e->info->pos.z, 82, 0x10000, 0, 0);
        func_0601df64(e->info, &vol, &pan);
        func_0601dbd8(D_060b1270[82], vol, pan, regs);
        u = ((unsigned short)regs[8] - 0x800) & 0xf800;
        regs[8] = (regs[8] & 0x7ff) | u | 0x100;
        func_0601dce8(e, regs);
    } else
        func_06028290(e->info->sect, e->info->pos.x, e->info->pos.y + 0x1e0000, e->info->pos.z, 36, 0x20000, 0, 0);
}
