#define SLOT_REG(n, r) (*(volatile short *)(0x05b00000 + (n) * 32 + (r)))
typedef struct { int a, f4, c, d; } snd_t;
extern int D_06069f90, D_06069f94, D_06063da4;
extern int D_06069ea0[32];
extern snd_t D_060b0a50[];
extern short D_06069f20[32];
extern char D_06069f88[8];

/* fill the free-voice queue with the next idle slots (skipping 16 and 17) */
void func_0601d5b8(void)
{
    int v;

    while (((D_06069f90 + 1) & 7) != D_06069f94) {
        for (;;) {
            v = D_06063da4 = (D_06063da4 + 1) & 31;
            if ((unsigned)(v - 16) <= 1)
                continue;
            if (D_06069ea0[v] == -1)
                break;
            if (D_060b0a50[D_06069f20[v]].f4 == -1)
                break;
        }
        D_06069f88[D_06069f90] = D_06063da4;
        D_06069f90 = (D_06069f90 + 1) & 7;
        SLOT_REG(D_06063da4, 0) &= 0x7ff;
        SLOT_REG(D_06063da4, 0) |= 0x1000;
        D_06069ea0[D_06063da4] = -1;
    }
}
