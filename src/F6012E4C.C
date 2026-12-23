extern int D_06061bd8, D_06061bdc;
extern int D_06066278[2][8];
extern int D_060662b8[2], D_060662c0[2];

/* empty the two memory pools (0 = low, 1 = high memory) that the level's data is loaded into */
void func_06012e4c(void)
{
    D_06066278[0][0] = D_06061bd8;
    D_06066278[1][0] = D_06061bdc;
    D_060662b8[0] = 0;
    D_060662b8[1] = 0;
    D_060662c0[0] = 0x300000;
    D_060662c0[1] = 0x6100000;
}
