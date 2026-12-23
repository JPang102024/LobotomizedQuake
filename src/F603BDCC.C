#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
typedef struct { char pad[16]; short wall, on, s20, s22, s24, s26; int f28, f32, f36, f40; } sw_t;
typedef struct { char pad[36]; sw_t *user; } edge_t;
extern edge_t *D_0607459c;
extern void D_0603bd38();

/* make a sound that plays now and then */
sw_t *func_0603bdcc(void)
{
    sw_t *m = (sw_t *)func_0602a7a0(D_0603bd38, 155, 6);

    m->wall = func_0602a944();
    m->s22 = func_0602a944();
    m->s24 = func_0602a944();
    m->on = (char)func_0602a924();
    m->f28 = 300;
    m->f32 = (short)func_0602a944();
    m->f36 = (short)func_0602a944();
    m->f40 = (short)func_0602a944();
    D_0607459c[m->wall].user = m;
    if (m->on)
        func_0602a684(m, D_060b1540);
    else
        func_0602a684(m, D_060c2620);
    return m;
}
