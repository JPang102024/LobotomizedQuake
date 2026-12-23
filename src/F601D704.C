#include "SCSP.H"
extern int D_06069ea0[32];

/* key off every slot playing v; re-key the last one */
void func_0601d704(int v)
{
    int i, last = -1;

    for (i = 0; i < 32; i++)
        if (D_06069ea0[i] == v) {
            SCSP_SLOT[i].r[0] &= 0x7ff;
            last = i;
            D_06069ea0[i] = -1;
        }
    if (last != -1)
        SCSP_SLOT[last].r[0] |= 0x1000;
}
