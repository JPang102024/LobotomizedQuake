#include "SCSP.H"
typedef struct { int a, f4, c, d; } snd_t;   /* 16 bytes */
extern snd_t D_060b0a50[];
extern short D_06069f20[32];
extern int D_06069ea0[32];

/* key off every slot whose sound is still valid; re-key the last one */
void func_0601d680(void)
{
    int i, last = -1;

    for (i = 0; i < 32; i++)
        if (D_060b0a50[D_06069f20[i]].f4 != -1) {
            last = i;
            SCSP_SLOT[i].r[0] &= 0x7ff;
            D_06069ea0[i] = -1;
        }
    if (last != -1)
        SCSP_SLOT[last].r[0] |= 0x1000;
}
