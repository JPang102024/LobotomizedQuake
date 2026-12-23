#include "ENT.H"
#include "SPAWN.H"
extern int D_060c2620, D_06064c8c;
extern ent_t *func_0602a7a0();
extern info_t *func_060134a4();
extern void func_0603d0ac(), func_0602a684(), func_0603cf40(), func_06036d28();

/* scenery object */
ent_t *func_0603d278(int type, parm_t *p, int c, int d, int f, int link)
{
    ent_t *e = func_0602a7a0(func_0603d0ac, type, 1);

    S32(e, 44) = link;
    S32(e, 48) = 0;
    if (type == 232 || type == 233 || type == 235 || type == 236 || type == 237 || type == 238) {
        e->info = func_060134a4(p->sect, 0x40000, 0x10000, 0, 0, 167, e);
        func_06037850(e, p);
        func_0602a684(e, D_060c2620);
        if (type == 233 || type == 238)
            switch (*(unsigned char *)((char *)e + 27)) {
            case 0:
                func_0603cf40(e, 31);
                break;
            case 1:
                func_0603cf40(e, 0);
                break;
            }
    } else
        e->kind = 0x2004;
    if (type == 38 || type == 232 || type == 233 || type == 234 || type == 235 || type == 236 || type == 237 || type == 238 || type == 239 || type == 240)
        return 0;
    e->info = func_060134a4(p->sect, 0x40000, 0x10000, 0, 0, 39, e);
    func_06037850(e, p);
    func_0602a684(e, D_060c2620);
    e->f20 = (int)&D_06064c8c;
    func_06036d28(e, 0);
    return e;
}
