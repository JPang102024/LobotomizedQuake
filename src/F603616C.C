extern unsigned short D_060ce3d0;

void func_0603616c(int on)
{
    if (on)
        D_060ce3d0 |= 0x10;
    else
        D_060ce3d0 &= 0xffef;
}
