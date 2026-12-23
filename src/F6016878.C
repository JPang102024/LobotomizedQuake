#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern int D_06068168, D_06068160, D_0606816c, D_06068164;
extern struct { int f0, f4, f8, f12, n, f20, *used, first; char c32; } D_06063c08[6];
extern pic_t D_060815c0[800];
extern void func_06034a50();

/* set up the six VRAM picture classes; returns the first free slot */
int func_06016878(int slot, int *count)
{
    unsigned i;
    int j;

    D_06068168 = 0;
    D_06068160 = 0;
    D_0606816c = 0;
    D_06068164 = 0;
    for (i = 0; i < 6; i++) {
        D_06063c08[i].used = (int *)func_06012f6c(1, (*count + 1) * 4);
        D_06063c08[i].n = *count++;
        D_06063c08[i].first = slot;
        D_06063c08[i].c32 = 0;
        for (j = 0; j < D_06063c08[i].n; j++) {
            D_06063c08[i].used[j] = 0;
            if (D_06063c08[i].f8)
                func_06034a50(slot++, D_06063c08[i].f8, D_06063c08[i].f12, D_06063c08[i].f20);
        }
        D_06063c08[i].used[j] = 0;
    }
    for (j = 0; j < 800; j++) {
        D_060815c0[j].rect = 0;
        D_060815c0[j].s8 = -1;
    }
    return slot;
}
