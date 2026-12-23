#include "SCSP.H"
extern int D_06069ea0[32];
extern short D_06069f20[32];

/* key off the slot playing (a, b) */
void func_0601d758(int a, int b)
{
    int i;

    for (i = 0; i < 32; i++)
        if (D_06069ea0[i] == a && D_06069f20[i] == b) {
            SCSP_SLOT[i].r[0] &= 0x7ff;
            SCSP_SLOT[i].r[0] |= 0x1000;
            D_06069ea0[i] = -1;
            return;
        }
}
