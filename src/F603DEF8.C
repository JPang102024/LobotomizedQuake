extern volatile unsigned short D_06064e18;
extern volatile int D_06064e28, D_06064e24;
extern volatile int D_06071538;
extern int D_06064e1c, D_06064e20;
extern short D_060cf0ca, D_060cf0c4;
extern void func_0603fbb4();
#define REG16(a) (*(volatile short *)(a))

/* called at every refresh: change to the new picture if it is ready */
void func_0603def8(void)
{
    int mode;

    if ((mode = D_06064e18) == 2) {
        if (D_06064e28) {
            func_0603fbb4();
            D_06071538 = mode;
            return;
        }
    } else if ((mode = D_06064e18) == 3) {
        if (D_06064e28) {
            REG16(0x25d00000) = D_060cf0ca | 8;
            REG16(0x25d00002) = D_060cf0c4 | 3;
            func_0603fbb4();
            D_06071538 = mode;
        }
    } else if (D_06064e18 == 0) {
        func_0603fbb4();
        D_06071538 = 4;
    } else {
        D_06064e24++;
        if (D_06064e1c == 1 && D_06064e20 - 1 <= D_06064e24)
            REG16(0x25d00002) = D_060cf0c4 | 2;
        if (D_06064e20 <= D_06064e24) {
            if (D_06064e28) {
                func_0603fbb4();
                D_06071538 = 1;
            }
            D_06064e24 = 0;
        }
    }
}
