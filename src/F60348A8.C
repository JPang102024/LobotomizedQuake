extern void func_0604bef4(unsigned short, int, int, int, unsigned short);

/* clear the screen to colour col, from line y down */
void func_060348a8(int y, unsigned short col)
{
    short *vram = (short *)0x25c00000;

    if (y > 0)
        func_0604bef4(col, 0, 0, 319, y);
    else
        func_0604bef4(col, 0, 0, 1, 1);
    func_060441e0(vram, 0, 32);
    vram[1] = 4;
    if (y > 104) {
        vram[0] = 0x1004;
        vram[2] = 232;
        vram[3] = col;
        vram[6] = -160;
        vram[7] = -15;
        vram[8] = 160;
        vram[9] = -15;
        vram[10] = 160;
        vram[11] = y - 120;
        vram[12] = -160;
        vram[13] = y - 120;
    } else
        vram[0] = 0x5000;
}
