extern int D_060662b8[2];
extern int D_06066278[2][8];
extern int D_06061bd8, D_06061bdc;

/* keep what is in the pools now, also when they are emptied */
void func_06012e8c(void)
{
    D_06061bd8 = D_06066278[0][D_060662b8[0]];
    D_06061bdc = D_06066278[1][D_060662b8[1]];
}
