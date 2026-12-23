extern int D_06064948, D_06064944;

/* the clouds move on, except in levels where the sky stands still */
void func_06036034(void)
{
    if (D_06064948 == 0)
        D_06064944++;
    else
        D_06064944 = 0;
}
