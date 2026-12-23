#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
typedef struct { char pad[16]; short sect, state, id, s22; int f24, f28, f32, f36, f40, f44; sector_t *f48; } lift_t;
extern int D_06064950;
extern sector_t *D_060745b8;
extern void func_060299a4(), func_06036474();

/* make a teleporter */
lift_t *func_06029cc0(void)
{
    lift_t *m = (lift_t *)func_0602a7a0(func_060299a4, 164, 2);

    func_0602a684(m, D_060c2620);
    m->id = D_06064950++;
    m->sect = func_0602a944();
    m->f44 = (short)func_0602a944();
    m->f24 = (short)func_0602a944();
    m->state = 0;
    m->f28 = 0;
    m->f48 = &D_060745b8[m->sect];
    m->f32 = (short)func_0602a944();
    m->f36 = -1;
    m->f40 = (short)func_0602a944();
    if (m->f40)
        func_06036474(m->sect, m);
    return m;
}
