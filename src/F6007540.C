extern char D_0607484c;
extern unsigned short D_0607488e, D_06074856;

static __inline__ unsigned int get_sr(void)
{
    unsigned int sr;
    __asm__ volatile ("stc sr,%0" : "=r" (sr));
    return sr;
}

static __inline__ void set_sr(unsigned int sr)
{
    __asm__ volatile ("ldc %0,sr" : : "r" (sr));
}

#define get_imask()   ((get_sr() & 0xf0) >> 4)

static __inline__ void set_imask(unsigned int m)
{
    unsigned int sr = get_sr();

    sr &= ~0xf0;
    sr |= m << 4;
    set_sr(sr);
}

/* reset input state with interrupts masked */
void func_06007540(void)
{
    unsigned int mask = get_imask();

    set_imask(0xff);
    D_0607484c = 0;
    D_0607488e = 0xffff;
    D_06074856 = 0xffff;
    set_imask(mask);
}
