#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
typedef struct { char pad[16]; short kind, s18, id, s22; int f24, f28, f32, f36, f40; } mover_t;
extern int D_06064950, D_06074a40[], D_06074c80;
extern void func_06037d20(), func_06036420(), func_060363bc();

/* make the talking head */
mover_t *func_06038588(int kind, int arg)
{
    mover_t *m = (mover_t *)func_0602a7a0(func_06037d20, 67, 2);

    func_0602a684(m, D_060c2620);
    m->id = D_06064950++;
    m->kind = kind;
    m->f40 = arg;
    m->s18 = 0;
    m->f28 = 0;
    m->f24 = 0;
    func_06036420(kind, m);
    if (D_06074a40[7] & 512) {
        func_060363bc(kind);
        D_06074c80 = 0;
        D_06074a40[7] &= ~512;
    }
    return m;
}
