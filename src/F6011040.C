#define TVSTAT (*(volatile short *)0x25f80004)
#define REG16(a) (*(volatile short *)(a))

/* fade the picture out over 32 frames with the colour offset registers */
void func_06011040(void)
{
    int i, t, r, g, b;

    REG16(0x25f80112) = 0;
    t = 0;
    for (i = 0; i < 32; i++) {
        t += 0x800;
        r = func_06012d68(t, 0, -0xff0000, 0, 0) >> 16;
        g = func_06012d68(t, 0, -0xff0000, 0, 0) >> 16;
        b = func_06012d68(t, 0, -0xff0000, 0, 0) >> 16;
        while (!(TVSTAT & 8))
            ;
        REG16(0x25f80114) = r & 511;
        REG16(0x25f80116) = g & 511;
        REG16(0x25f80118) = b & 511;
        while (TVSTAT & 8)
            ;
    }
}
