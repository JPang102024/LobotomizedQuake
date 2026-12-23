extern struct { int have; char pad[66]; short cur, flash; char pad2[37]; char gun; } D_06074a40, D_06074be0;
extern void func_0603d618(), func_0603d6ac();

/* draw the row of weapon icons */
void func_0600cbb0(void)
{
    short x[8];
    char buf[4];
    int i;

    x[0] = -152;
    x[1] = -152;
    x[2] = -129;
    x[3] = -105;
    x[4] = -80;
    x[5] = -56;
    x[6] = -32;
    x[7] = -8;
    for (i = 1; i <= 7; i++) {
        if ((D_06074a40.have & ((1 << i) << 8)) && !(D_06074be0.have & ((1 << i) << 8))) {
            D_06074be0.gun = D_06074a40.gun;
            if (D_06074be0.gun)
                D_06074be0.flash = 30;
            D_06074be0.cur = D_06074a40.gun;
            D_06074be0.have |= (1 << i) << 8;
        }
        if (D_06074a40.have & ((1 << i) << 8)) {
            if (D_06074a40.gun == i)
                buf[0] = i + 87;
            else
                buf[0] = i + 80;
            buf[1] = 0;
            if (D_06074be0.flash != 0 && i == D_06074be0.cur) {
                buf[0] = i + 94;
                func_0603d6ac(x[i], 71, buf, 0, (D_06074be0.flash & 15) * 2, 30 - (D_06074be0.flash & 30), 64);
                D_06074be0.flash--;
            } else
                func_0603d618(x[i], 71, buf, 0, 64);
        }
    }
}
