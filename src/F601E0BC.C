#include "SCSP.H"
extern int D_06069ea0[32];
extern short D_06063da2;

/* set register 6 and the level/pan register 11 of every slot playing "key" */
void func_0601e0bc(int key, int a, int b)
{
    int i;

    for (i = 0; i < 32; i++)
        if (D_06069ea0[i] == key) {
            SCSP_SLOT[i].r[6] = a;
            SCSP_SLOT[i].r[11] = (D_06063da2 << 13) | (b << 8);
        }
}
