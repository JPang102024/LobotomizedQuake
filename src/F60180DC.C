extern unsigned short D_06061bf8[];
extern int D_06069364[16][16], D_06069764[16][16];

/* start the ripples on water from random heights */
void func_060180dc(void)
{
    int i, j, k = 0;

    for (i = 0; i < 16; i++)
        for (j = 0; j < 16; j++) {
            D_06069364[i][j] = D_06061bf8[k++] << 4;
            D_06069764[i][j] = 0;
        }
}
