extern int D_06066278[][8];
extern int D_060662b8[], D_060662c0[];

/* how much is free in pool i */
int func_06012eb8(int i)
{
    return D_060662c0[i] - D_06066278[i][D_060662b8[i]];
}
