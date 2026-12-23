extern int D_0605bc58, D_06074a24, D_06074c60, D_06074b70, D_06074c50, D_06074a40[];
extern void func_0603d618();

/* draw the icons of the powers and runes the player holds */
void func_0600c74c(void)
{
    short x[4];
    char buf[4];
    int i;

    x[0] = 120;
    x[1] = 128;
    x[2] = 136;
    x[3] = 144;
    buf[1] = 0;
    if (D_0605bc58 & 1) {
        buf[0] = 102;
        func_0603d618(24, 71, buf, 0, 64);
    }
    if (D_0605bc58 & 2) {
        buf[0] = 103;
        func_0603d618(40, 71, buf, 0, 64);
    }
    if (D_06074a24) {
        buf[0] = 104;
        func_0603d618(56, 71, buf, 0, 64);
    }
    if (D_06074c60) {
        buf[0] = 105;
        func_0603d618(72, 71, buf, 0, 64);
    }
    if (D_06074b70) {
        buf[0] = 106;
        func_0603d618(88, 71, buf, 0, 64);
    }
    if (D_06074c50) {
        buf[0] = 107;
        func_0603d618(104, 71, buf, 0, 64);
    }
    for (i = 0; i < 4; i++) {
        if (D_06074a40[0] & (0x10000 << i)) {
            buf[0] = i + 108;
            buf[1] = 0;
            func_0603d618(x[i], 71, buf, 0, 0);
        }
    }
}
