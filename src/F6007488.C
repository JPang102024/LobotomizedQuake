extern volatile int D_06074888, D_060745c4, D_060745c0;
extern volatile char D_060573a4;
extern void (*D_0600026c)();
extern void func_0603def8();
#define REG16(a) (*(volatile short *)(a))

/* start of the screen refresh: change picture if one is ready, and fade all colours with the offset registers */
void func_06007488(void)
{
    func_0603def8();
    if (D_060573a4 && (func_0604b404() & 32))
        D_0600026c();
    if (D_06074888) {
        D_060745c4 += D_06074888;
        if (D_06074888 > 0 && D_060745c4 > D_060745c0) {
            D_060745c4 = D_060745c0;
            D_06074888 = 0;
        }
        if (D_06074888 < 0 && D_060745c4 < D_060745c0) {
            D_060745c4 = D_060745c0;
            D_06074888 = 0;
        }
        REG16(0x25f80114) = D_060745c4 & 511;
        REG16(0x25f80116) = D_060745c4 & 511;
        REG16(0x25f80118) = D_060745c4 & 511;
    }
}
