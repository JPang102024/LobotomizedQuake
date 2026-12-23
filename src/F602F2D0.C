extern int D_0606b63c[], D_0606b6fc;
extern int *D_0606b57c[];
extern short *D_0606b4bc[];

/* unpack a zero-run/RLE sprite into VDP1 RAM */
void func_0602f2d0(int idx)
{
    int *next;
    int *hdr;
    unsigned char *src;
    short *dst, *pal;
    int w, h, n, i, run;

    D_0606b63c[idx] = *&D_0606b6fc;
    next = &D_0606b6fc;
    dst = (short *)(0x25c00000 + *next);
    hdr = D_0606b57c[idx];
    w = hdr[0];
    h = hdr[1];
    pal = D_0606b4bc[idx];
    n = w * h;
    src = (unsigned char *)(hdr + 2);
    i = 0;
    while (i < n) {
        for (run = *src++; run; run--) {
            *dst++ = 0;
            i++;
        }
        for (run = *src++; run; run--) {
            i++;
            *dst++ = pal[*src++];
        }
    }
    n = w * h * 2;
    *next = D_0606b6fc + n;
}
