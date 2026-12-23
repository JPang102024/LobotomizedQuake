extern short *D_0606816c;
extern void func_0601601c();

#define RGB(r, g, b) (0x8000 | ((b) << 10) | ((g) << 5) | (r))
#define SUB(c) do { c -= k; if (c < 0) c = 0; } while (0)

/* load the palette and build four darker copies plus a white one */
void func_0601739c(int f)
{
    int n;
    short *cram = (short *)0x25f00000;
    int i, j, k, r, g, b;

    func_0601601c(f, &n, 4);
    D_0606816c = (short *)func_06012f6c(1, n);
    func_0601601c(f, D_0606816c, n);
    {
    unsigned short pal[256];
    short *src = D_0606816c;

    for (i = 0; i < 256; i++)
        cram[i] = src[i];
    for (k = 1; k <= 4; k++) {
        for (i = 0; i < 256; i++) {
            r = src[i] & 31;
            g = ((unsigned short)src[i] >> 5) & 31;
            b = ((unsigned short)src[i] >> 10) & 31;
            r -= k;
            if (r < 0)
                r = 0;
            g -= k;
            if (g < 0)
                g = 0;
            b -= k;
            if (b < 0)
                b = 0;
            pal[i] = 0x8000 | (b << 10) | (g << 5) | r;
        }
        for (j = 0; j < 256; j++)
            cram[k * 256 + j] = pal[j];
    }
    for (i = 0; i < 256; i++)
        pal[i] = 0xffff;
    pal[0] = 0x8000;
    for (j = 0; j < 256; j++)
        cram[0x500 + j] = pal[j];
    }
}
