extern unsigned short D_060ce3d0, D_06064e54;

/* no sky, from the next picture on */
void func_060361c0(void)
{
    D_060ce3d0 &= 0xffef;
    if (D_06064e54 == 0)
        D_06064e54 = 1;
}
