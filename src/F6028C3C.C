typedef struct { char pad[16]; short kind, s18; int f20, f24, f28, f32, f36, f40, f44, f48; } mover_t;
extern int D_060c2620;
extern void func_06028a88();
extern void func_0602a684(), func_0602a8c0();

/* make a floor that drops */
mover_t *func_06028c3c(int kind)
{
    mover_t *m = (mover_t *)func_0602a7a0(func_06028a88, 52, 3);

    func_0602a684(m, D_060c2620);
    func_0602a8c0(kind, m);
    m->kind = kind;
    m->f20 = 0;
    m->f24 = 0;
    m->f32 = 0;
    m->f36 = (short)func_0602a944();
    m->f44 = (short)func_0602a944();
    m->f48 = (short)func_0602a944();
    m->s18 = 0;
    m->f28 = 0;
    return m;
}
