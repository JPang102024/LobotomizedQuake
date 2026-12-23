#include "ENT.H"
#include "PAD.H"
extern int D_06063d60, D_0606935c, D_06069364[16][16], D_06069764[16][16];
extern info_t *D_06074b74;
extern char D_0606925c[16][16];

/* animate the ripple height field while it is active */
void func_06018144(void)
{
    int i, j, v;

    D_06063d60 += 2;
    if (D_06063d60 > 61)
        D_06063d60 = 0;
    if (D_06074b74->flags & 16)
        D_0606935c = 5;
    if (D_0606935c) {
        D_0606935c--;
        for (i = 0; i < 16; i++)
            for (j = 0; j < 16; j++) {
                D_06069364[i][j] += D_06069764[i][j] >> 8;
                v = (D_06069364[i][j] >> 16) + 6;
                if (v < 0)
                    v = 0;
                if (v > 18)
                    v = 18;
                D_0606925c[i][j] = v;
            }
        for (i = 0; i < 16; i++)
            for (j = 0; j < 16; j++)
                D_06069764[i][j] += D_06069364[(i + 1) & 15][j & 15] + D_06069364[(i - 1) & 15][j & 15] + D_06069364[i & 15][(j + 1) & 15] + D_06069364[i & 15][(j - 1) & 15] - D_06069364[i][j] * 4;
    }
}
MORE_FOLLOWS
