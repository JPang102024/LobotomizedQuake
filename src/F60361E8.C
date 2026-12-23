typedef struct { char c0, c1, c2, c3, c4, c5, c6, c7; short s8, s10; int f12[32]; } scl_t;
extern unsigned short D_060ce3d0, D_06064e54, D_060ce660[8];
extern unsigned char D_060ce5e0;
extern short D_06071200[];
extern void func_0601601c(), func_060409d0(), func_06040a2c(), func_06041518(), func_06042898();
#define SET(reg, mask, val, flag) (D_060ce5e0 |= (flag), (reg) = ((reg) & (mask)) | (val))

/* load the sky picture from file f and set up its scrolling screen */
void func_060361e8(int f)
{
    scl_t s;
    int map;
    int i, k, x, y;

    func_06042898(0x25e7fffe, 1, D_06071200);
    *(short *)0x25e7fffe = 0x8000;
    func_0601601c(f, D_06071200, 32);
    for (i = 0; i < 16; i++) {
        int a = (i + 256) * 2;

        *(volatile short *)(a + 0x25f00000) = D_06071200[i];
    }
    func_0601601c(f, 0x25e00000, 0x20000);
    func_06042aa4(0x25e40000, 1, 1, 0);
    for (k = 0, map = 0x25e20000; k < 64; k++)
        for (y = 0; y < 32; y++)
            for (x = 0; x < 32; x++) {
                int a = k * 2048 + x * 2 + y * 64;

                *(volatile short *)(a + map) = k * 16 + x % 4 + y % 4 * 4;
            }
    func_060409d0(&s);
    s.c0 = 1;
    s.c1 = 1;
    s.c2 = 1;
    s.c3 = 0;
    s.c5 = 0;
    s.c6 = 0;
    s.c7 = 0;
    for (i = 0; i < 16; i++)
        s.f12[i] = 0x20000;
    s.s10 = 0x4000;
    func_06040a2c(1, &s);
    SET(D_060ce660[3], 0xfff0, 1, 0x80);
    D_060ce3d0 |= 0x1000;
    D_060ce5e0 |= 0x80;
    D_060ce660[6] |= 0x10;
    func_06041518(1, 18);
    if (D_06064e54 == 0)
        D_06064e54 = 1;
}
