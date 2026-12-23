typedef struct { char pad[16]; short s16, s18, s20, s22, s24, s26, s28; } trig_t;
extern int D_060c2620;
extern void func_0603b6a4();
extern void func_0602a684();

/* make a counter: waits for several signals, then sends one */
trig_t *func_0603b780(void)
{
    trig_t *m = (trig_t *)func_0602a7a0(func_0603b6a4, 147, 0);

    func_0602a684(m, D_060c2620);
    m->s16 = 0;
    m->s18 = func_0602a944();
    m->s20 = func_0602a944();
    m->s22 = func_0602a944();
    m->s24 = func_0602a944();
    m->s26 = func_0602a944();
    m->s28 = func_0602a944();
    return m;
}
