#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern area_t *D_060745b4;
extern int D_06074a40[];
extern void func_06037a88(), func_0601523c(), func_06037694();

/* make that */
ent_t *func_06037b78(int kind)
{
    typedef struct { char pad[16]; short kind, s18; int f20, f24, f28, h; } mover_t;
    mover_t *m = (mover_t *)func_0602a7a0(func_06037a88, 61, 3);
    vec_t v;
    int sect, a, b;

    func_0602a684(m, D_060c2620);
    func_0602a8c0(kind, m);
    m->kind = kind;
    m->f20 = 0;
    m->f24 = 0;
    m->f28 = 0;
    sect = D_060745b4[m->kind].pad[2];
    v.x = 0;
    v.y = 0;
    v.z = 0;
    a = func_06012730(sect, &v);
    b = func_0601261c(sect, &v);
    m->h = (b - a) >> 16;
    func_0601523c(m->kind, 0, -120, 0);
    m->h += 120;
    if (!(D_06074a40[7] & 0x800))
        func_06037694(m, m->h << 16);
    return (ent_t *)m;
}
