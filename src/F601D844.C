extern int D_06063d94, D_06069f80, D_06063d9c, D_06063da0, D_06069f90, D_06069f94, D_06069ea0[32];
extern char D_06069f60[32];
extern void func_0601d7a8(), func_0601d5b8();
#define COMREG (*(volatile char *)0x2010001f)
#define SF (*(volatile char *)0x20100063)

static __inline__ void set_level(int *p, int v)
{
    *p = v < 0 ? 0 : v;
    *p = v > 7 ? 7 : v;
}

/* start the sound processor with the 68000 stopped and all slots silent */
void func_0601d844(void)
{
    int i, b;
    volatile char *sf = &SF, *com = &COMREG;

    while (*sf & 1)
        ;
    *sf = 1;
    *com = 7;
    *(volatile short *)0x25b00400 = 512;
    while (*sf & 1)
        ;
    D_06063d94 = 0;
    D_06069f80 = 0;
    for (i = 0; i < 32; i++) {
        *(volatile short *)(0x5b00000 + i * 32) = 0;
        func_0601d7a8(i);
    }
    set_level(&D_06063d9c, D_06063d9c);
    *(volatile char *)0x5b00217 = D_06063d9c << 5;
    *(volatile char *)0x5b00220 = D_06063d9c << 5;
    set_level(&D_06063da0, D_06063da0);
    for (i = 0; i < 32; i++) {
        D_06069ea0[i] = -1;
        D_06069f60[i] = 0;
    }
    D_06069f90 = 0;
    D_06069f94 = 0;
    func_0601d5b8();
    func_0601d5b8();
    func_0601d5b8();
    func_0601d5b8();
}
