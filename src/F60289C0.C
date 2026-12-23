#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { char pad[16]; short kind, s18; int ang, f24, f28; short amp; } mover_t;
extern void func_0602896c(), func_06037694();

/* make that, and start it somewhere in its movement */
mover_t *func_060289c0(int kind)
{
    mover_t *m = (mover_t *)func_0602a7a0(func_0602896c, 51, 3);
    int a, n;

    func_0602a684(m, D_060b1540);
    func_0602a8c0(kind, m);
    m->amp = func_0602a944();
    n = func_0602a944();
    m->kind = kind;
    m->ang = 0;
    m->f24 = 0;
    for (a = 0; a < n << 16; a += 0x30000) {
        m->ang = func_06013018(m->ang + 0x30000);
        func_06037694(m, func_0604b710(m->ang) << (2 - m->amp));
    }
    return m;
}
