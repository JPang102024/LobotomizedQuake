extern int D_06069f98[50];
extern int D_0606a060;

/* forget all thrown fragments */
void func_060212d4(void)
{
    int i;

    for (i = 0; i < 50; i++)
        D_06069f98[i] = 0;
    D_0606a060 = 0;
}
