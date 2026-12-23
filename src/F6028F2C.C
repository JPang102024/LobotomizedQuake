#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
typedef struct { short k, t; char pad[12]; short kind, s18; int f20, f24, f28; short s32, s34, s36, s38; } mover_t;
extern void func_06028cb4(), func_060376c0();

/* make a platform between two heights; kind 63 starts at the lower one */
mover_t *func_06028f2c(int kind, int size, short lo, short hi)
{
    mover_t *m = (mover_t *)func_0602a7a0(func_06028cb4, size, 3);

    func_0602a684(m, D_060c2620);
    func_0602a8c0(kind, m);
    m->kind = kind;
    m->s18 = 0;
    m->f20 = 0;
    m->s32 = hi - lo;
    m->s34 = 0;
    m->s36 = func_0602a944();
    m->f28 = 0;
    m->s38 = -1;
    if (m->k == 63) {
        func_060376c0(m, -m->s32);
        m->s38 = 1;
    }
    return m;
}
