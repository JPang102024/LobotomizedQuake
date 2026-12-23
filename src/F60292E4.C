typedef struct { char pad[16]; short kind, s18; int f20, f24, f28, f32, f36, f40; short s44; } mover_t;
extern int D_060c2620;
extern void func_060291a8();
extern void func_0602a684(), func_0602a8c0();

/* make a two-step lift */
mover_t *func_060292e4(int kind)
{
    mover_t *m = (mover_t *)func_0602a7a0(func_060291a8, 60, 3);

    func_0602a684(m, D_060c2620);
    func_0602a8c0(kind, m);
    m->kind = kind;
    m->s18 = 0;
    m->f20 = 0;
    m->f40 = (short)func_0602a944();
    m->f36 = (short)func_0602a944();
    m->f32 = (short)func_0602a944();
    m->s44 = func_0602a944();
    return m;
}
