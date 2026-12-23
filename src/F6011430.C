#define TVSTAT (*(volatile short *)0x25f80004)
extern char *func_06012f6c();
extern void func_06012e4c(), func_06013248(), func_0603ddc8(), func_0601d844(), func_0601d534(), func_0601d58c(), func_0601601c();
extern void func_06034b44(), func_06035514(), func_06035cb8(), func_0603de80(), func_0601dbd8(), func_0601d704(), func_06012f80(), func_06015fc0();

/* play the picture and sound file */
void func_0601143c(void)
{
    int w, h;
    int left, rate, bits, spare;
    int n;
    short *buf;
    int f, y, i, x, j, size, slot, wait;
    short *s;
    char *d;

    func_06012e4c();
    buf = (short *)func_06012f6c(1, 0x15e00);
    func_06013248(1);
    func_0603ddc8(0xfffe);
    func_0601d844();
    func_0601d534(15);
    func_0601d58c(7);
    f = func_06015f54("+SKANK.DAT");
    for (n = 0; n < 53; n++) {
        func_0601601c(f, &w, 4);
        func_0601601c(f, &h, 4);
        func_0601601c(f, buf, w * (h + h));
        if (h > 240)
            h = 240;
        y = 0;
        s = buf;
        for (i = 0; i < (240 - h) / 2; i++, y++) {
            for (x = 0; x < 320; x++)
                *(volatile short *)(0x25c80000 + (y * 1024 + x * 2)) = 0x8000;
        }
        for (i = 0; i < h; i++, y++) {
            x = 0;
            for (j = 0; j < (320 - w) / 2; j++, x++) {
                *(volatile short *)(0x25c80000 + (y * 1024 + x * 2)) = 0x8000;
            }
            for (j = 0; j < w; j++, x++) {
                *(volatile short *)(0x25c80000 + (y * 1024 + x * 2)) = *s++;
            }
            for (; x < 320; x++)
                *(volatile short *)(0x25c80000 + (y * 1024 + x * 2)) = 0x8000;
        }
        for (; y < 240; y++)
            for (x = 0; x < 320; x++)
                *(volatile short *)(0x25c80000 + (y * 1024 + x * 2)) = 0x8000;
        func_06034b44();
        func_06035514(0, 0);
        func_06035cb8();
        func_0603de80();
        func_0601601c(f, &left, 4);
        func_0601601c(f, &rate, 4);
        func_0601601c(f, &bits, 4);
        func_0601601c(f, &spare, 4);
        slot = 0;
        if (bits == 16) {
            size = 366;
            wait = 32;
        } else {
            size = 367;
            wait = 32;
        }
        {
            short rr[14], *r = rr;

            do {
                if (left > size) {
                    func_0601601c(f, 0x05a00000 + slot * size, size);
                    left -= size;
                } else if (left > 0) {
                    d = (char *)(0x05a00000 + slot * size);
                    func_060441e0(d, 0, size);
                    func_0601601c(f, d, left);
                    left = 0;
                } else {
                    func_060441e0(0x05a00000 + slot * size, 0, size);
                    left -= size;
                }
                slot = (slot + 1) & 63;
                if (wait-- < 0) {
                    while (TVSTAT & 8)
                        ;
                    while (!(TVSTAT & 8))
                        ;
                }
                if (wait == 0) {
                    func_0601dbd8(0, 0, 0, r);
                    r[0] = 0x1820;
                    if (bits == 8)
                        r[0] |= 16;
                    rr[1] = 0;
                    rr[2] = 0;
                    if (bits == 8)
                        rr[3] = size * 64;
                    else
                        rr[3] = size * 32;
                    rr[8] = rate;
                    *(int *)&r[12] = 0;
                    func_0601dce8(0, r);
                }
            } while (left >= -size * 120);
        }
        func_0601d704(0);
    }
    func_06012f80(buf);
    func_06015fc0(f);
}
