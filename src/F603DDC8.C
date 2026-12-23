#define REG16(a) (*(volatile unsigned short *)(a))
extern volatile unsigned short D_06064e18;
extern volatile int D_06064e1c;
extern volatile int D_06064e20;
extern unsigned short D_060cf0c4;

/* select the display mode (0xffff / 0xfffe special; bit 15 = flag) */
void func_0603ddc8(int mode)
{
    unsigned int m = (unsigned short)mode;

    if (m == 0xffff) {
        D_06064e18 = 2;
        D_06064e1c = 0;
        REG16(0x25d00002) = D_060cf0c4 | 3;
        D_06064e20 = m;
        return;
    }
    if (m == 0xfffe) {
        D_06064e18 = 3;
        D_06064e1c = 0;
        D_06064e1c = 1;
        REG16(0x25d00002) = D_060cf0c4 | 3;
        D_06064e20 = m;
        return;
    }
    if (m >> 15)
        D_06064e1c = 0;
    else
        D_06064e1c = 1;
    m &= 0x7fff;
    if (m == 0)
        goto z;
    if ((int)m != 1)
        D_06064e18 = 1;
    else {
    z:
        D_06064e18 = 0;
    }
    D_06064e20 = m;
    if (D_06064e18 == 0)
        REG16(0x25d00002) = D_060cf0c4;
    else
        REG16(0x25d00002) = D_060cf0c4 | 3;
}
