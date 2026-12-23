typedef struct { char pad[16]; short kind, s18; int f20, f24, f28; short s32, s34; } mover_t;
extern int D_060c2620;
extern void func_0602883c();
extern void func_0602a684(), func_0602a8c0(), func_060376c0();

/* make that */
mover_t *func_060288f4(int kind)
{
    mover_t *m = (mover_t *)func_0602a7a0(func_0602883c, 59, 3);

    func_0602a684(m, D_060c2620);
    func_0602a8c0(kind, m);
    m->kind = kind;
    m->s18 = 0;
    m->f24 = 0;
    m->s32 = func_0602a944();
    m->f28 = 0;
    func_060376c0(m, (short)func_0602a944());
    return m;
}
