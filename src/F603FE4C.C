extern unsigned short D_060ce3b0, D_06064e54;
extern unsigned short D_06064e62[16];
extern unsigned char D_060ce5e0;
extern unsigned short D_060ce618[4], D_060cec78[4], D_060ce660;

#define SET(reg, mask, val, flag) (D_060ce5e0 |= (flag), (reg) = ((reg) & (mask)) | (val))

/* reset VDP2 shadow registers (sprite/colour/priority) and mark them dirty */
void func_0603fe4c(int n)
{
    n &= 15;
    D_060ce3b0 |= D_06064e62[n];
    if (D_06064e54 == 0)
        D_06064e54 = 1;
    SET(D_060ce618[0], 0xff00, 8, 0x10);
    SET(D_060ce618[0], 0x00ff, 0x800, 0x10);
    SET(D_060ce618[1], 0xff00, 8, 0x10);
    SET(D_060ce618[1], 0x00ff, 0x800, 0x10);
    SET(D_060ce618[2], 0xff00, 8, 0x10);
    SET(D_060ce618[2], 0x00ff, 0x800, 0x10);
    SET(D_060ce618[3], 0xff00, 8, 0x10);
    SET(D_060ce618[2], 0x00ff, 0x800, 0x10);
    SET(D_060cec78[0], 0xfff0, 7, 0x40);
    SET(D_060cec78[0], 0xf0ff, 0x700, 0x40);
    SET(D_060cec78[1], 0xfff0, 7, 0x40);
    SET(D_060cec78[1], 0xf0ff, 0x700, 0x40);
    SET(D_060cec78[2], 0xfff0, 7, 0x40);
    SET(D_060cec78[2], 0xf0ff, 0x700, 0x40);
    SET(D_060cec78[3], 0xfff0, 7, 0x40);
    SET(D_060cec78[3], 0xf0ff, 0x700, 0x40);
    SET(D_060ce660, 0xfff0, 3, 0x80);
    SET(D_060ce660, 0xffdf, 0x20, 0x80);
    SET(D_060ce660, 0xffef, 0, 0x80);
    SET(D_060ce660, 0x0fff, 0x3000, 0x80);
    SET(D_060ce660, 0xf0ff, 0, 0x80);
}
