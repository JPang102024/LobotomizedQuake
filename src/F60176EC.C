extern short D_0609fd60[][33];

/* store 32 shades as row i of the light table */
void func_060176ec(int i, short *src)
{
    int k;

    for (k = 0; k < 32; k++)
        D_0609fd60[i][k] = src[k];
    D_0609fd60[i][32] = D_0609fd60[i][31];
}
