#include "ENT.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_0606401a[], D_0606401e[];
typedef struct { short a[13]; char lit, c27; } sect_t;     /* 28 bytes */
extern sect_t *D_060745b8;
extern void func_06027cb8(), func_06017724();

/* torches, flames and other fixed lights */
ent_t *func_06027eb0(parm_t *p, int type)
{
    ent_t *e;
    int flags = 0;

    e = (ent_t *)func_0602a7a0(func_06027cb8, type, 1);
    switch (type) {
    case 109:
    case 110:
        flags = 128;
        break;
    case 111:
    case 112:
    case 113:
        flags = 0x2000000;
        break;
    }
    e->info = (info_t *)func_060134a4(p->sect, 0x10000, 0x10000, 0, 0, flags | 39, e);
    func_06037850(e, p);
    e->info->pos = p->pos;
    e->info->f32 = p->ang;
    func_0602a684(e, D_060c2620);
    S8(e, 32) = 0;
    S16(e, 26) = 0;
    e->f20 = (int)D_0606401a;
    func_06036d28(e, 0);
    switch (e->kind) {
    case 109:
        func_06017724(1, 28, 28, 30);
        D_060745b8[p->sect].lit = 1;
    case 110:
        S16(e, 24) = 0;
        break;
    case 111:
    case 112:
    case 113:
        e->f20 = (int)D_0606401e;
        func_06036d28(e, 0);
        S16(e, 24) = 0;
        e->f28 = 0;
        break;
    }
    e->info->s74 = 16;
    return e;
}
