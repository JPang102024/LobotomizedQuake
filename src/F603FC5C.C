extern unsigned short D_060ce3be, D_06064e54;

/* how the colour memory is used: 0, 1 or 2 */
void func_0603fc5c(unsigned int mode)
{
    switch (mode) {
    case 0:
        D_060ce3be &= 0xfff;
        break;
    case 1:
        D_060ce3be = (D_060ce3be & 0xfff) | 0x1000;
        break;
    case 2:
        D_060ce3be = (D_060ce3be & 0xfff) | 0x2000;
        break;
    }
    if (D_06064e54 == 0)
        D_06064e54 = 1;
}
