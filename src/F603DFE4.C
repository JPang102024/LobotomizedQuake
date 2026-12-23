#define REG16(a) (*(volatile unsigned short *)(a))
extern unsigned short D_060cf0c8, D_060cf0c4, D_060cf0ca;
extern volatile int D_06071538;
extern volatile int D_06064e28, D_06064e2c;
extern int D_060655e4;

/* VDP2 display/interlace update at vblank */
void func_0603dfe4(void)
{
    if (D_060cf0c8) {
        if (REG16(0x25f80004) & 2)
            REG16(0x25d00002) = D_060cf0c4 | 12;
        else
            REG16(0x25d00002) = D_060cf0c4 | 8;
        D_06071538 = 0;
        D_06064e28 = 0;
        return;
    }
    if (D_06071538 == 0)
        return;
    if (D_06071538 == 2 && D_060655e4 && !(REG16(0x25d00010) & 2))
        D_06064e2c = 1;
    else {
        if (D_06071538 == 3)
            REG16(0x25d00000) = D_060cf0ca;
        else if (D_06071538 == 1 || D_06071538 == 2)
            REG16(0x25d00002) = D_060cf0c4 | 3;
        D_06071538 = 0;
        D_06064e2c = 0;
    }
    D_06064e28 = 0;
}
