extern void func_060176ec();

#define RGB(r, g, b) ((short)0x8000 | ((b) << 10) | ((g) << 5) | (r))

/* build the colour ramp for particles */
void func_0603ce1c(int r, int g, int b)
{
    short pal[32];
    int i, x, y, z;

    for (i = 0; i < 24; i++) {
        x = func_06012d68(i * 0xaaa, 0, r * 0x3000, 0x180000, r * 0x3000) >> 16;
        y = func_06012d68(i * 0xaaa, 0, g * 0x3000, 0x180000, g * 0x3000) >> 16;
        z = func_06012d68(i * 0xaaa, 0, b * 0x3000, 0x180000, b * 0x3000) >> 16;
        pal[i] = RGB(x, y, z);
    }
    for (; i < 32; i++)
        pal[i] = RGB(i, i, i);
    func_060176ec(0, pal);
}
