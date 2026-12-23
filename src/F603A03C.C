#include "ENT.H"
#include "SPAWN.H"
extern int D_060b1540;
extern short *D_060b0a20;
extern ent_t *func_0602a7a0();
extern info_t *func_060134a4();
extern void func_0602a684(), func_06039ed8();

/* key door, button or trigger */
ent_t *func_0603a03c(parm_t *p, int kind)
{
    ent_t *e = func_0602a7a0(func_06039ed8, kind, 1);

    func_0602a684(e, D_060b1540);
    e->info = func_060134a4(p->sect, 0x50000, 0x10000, 0, 0, 167, e);
    func_06037850(e, p);
    switch (kind) {
    case 256:
        S32(e, 84) = 1;
        S32(e, 96) = 255;
        break;
    case 258:
        S32(e, 84) = 2;
        S32(e, 96) = 257;
        break;
    case 260:
        S32(e, 84) = 3;
        S32(e, 96) = 259;
        break;
    case 262:
        S32(e, 84) = 4;
        S32(e, 96) = 261;
        break;
    case 264:
        S32(e, 84) = 5;
        S32(e, 96) = 263;
        break;
    }
    S32(e, 88) = p->ang >> 16;
    S32(e, 92) = (unsigned char)p->flags + 5000;
    S32(e, 100) = (unsigned char)p->link;
    S32(e, 104) = 0;
    S16(e, 24) = 1;
    S32(e, 60) = 0;
    S32(e, 64) = 0;
    S32(e, 68) = 0x60000;
    e->info->f76 = 0;
    e->info->f80 = 0;
    if (S32(e, 100) & 2)
        S16(e, 24) = 0;
    e->info->s70 = D_060b0a20[kind];
    e->info->f40 = 0;
    if (S32(e, 100) & 16) {
        p->flags = 136;
        switch (e->kind) {
        case 256: func_0603a490(p, 255); break;
        case 258: func_0603a490(p, 257); break;
        case 260: func_0603a490(p, 259); break;
        case 262: func_0603a490(p, 261); break;
        case 264: func_0603a490(p, 263); break;
        }
    }
    return e;
}
