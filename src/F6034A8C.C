typedef struct { unsigned short addr, size; } tex_t;
extern tex_t D_0606b7e0[];
extern int D_060c3df0;
extern void func_06034704();

/* allocate VDP1 memory for texture n (once) and upload its pixels */
void func_06034a8c(int n, int mode, int w, int h, int pix)
{
    int size = w * h;

    if (mode > 39)
        size *= 2;
    if (mode <= 8)
        size >>= 1;
    if (D_0606b7e0[n].addr == 0) {
        D_0606b7e0[n].addr = D_060c3df0 >> 3;
        D_060c3df0 = (D_060c3df0 + size + 31) & ~31;
        D_0606b7e0[n].size = ((w >> 3) << 8) | h;
    }
    if (pix)
        func_06034704(pix, 0x25c00000 + D_0606b7e0[n].addr * 8, size);
}
