extern unsigned short D_060ce3b0, D_06064e54;

/* switch the television picture on or off */
void func_06013248(int on)
{
    if (on)
        D_060ce3b0 |= 0x8000;
    else
        D_060ce3b0 &= 0x7fff;
    *(volatile unsigned short *)0x25f80000 = D_060ce3b0;   /* VDP2 TVMD */
    if (D_06064e54 == 0)
        D_06064e54 = 1;
}
