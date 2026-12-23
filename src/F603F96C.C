extern int D_06064e50, D_060ce580[];
extern int *D_06064e5c;
extern unsigned short D_060ce444;
extern int func_0604c5c4();
extern void func_06042dd0();

/* set the scale of the selected VDP2 scroll screen */
void func_0603f96c(int x, int y)
{
    int sx = x, sy = y;
    int *p;

    switch (D_06064e50) {
    case 4:
    case 8:
        if (sx > 0xff0000)
            sx = 0xff0000;
        else if (sx < 0x4000)
            sx = 0x4000;
        else if (sx == 0)
            sx = 0x10000;
        if (sy > 0xff0000)
            sy = 0xff0000;
        else if (sy < 0x4000)
            sy = 0x4000;
        else if (sy == 0)
            sy = 0x10000;
    case 1:
    case 2:
        sx = func_0604c5c4(0x10000, sx);
        sy = func_0604c5c4(0x10000, sy);
    }
    switch (D_06064e50) {
    case 4:
        D_060ce580[2] = sx;
        D_060ce580[3] = sy;
        break;
    case 8:
        D_060ce580[6] = sx;
        D_060ce580[7] = sy;
        break;
    case 1:
        p = D_06064e5c;
        p[19] = sx;
        p[20] = sy;
        if (D_060ce444 & 0xff)
            func_06042dd0(0, 0, 0);
        break;
    case 2:
        p = D_06064e5c;
        p += 26;
        p[19] = sx;
        p[20] = sy;
        if (D_060ce444 & 0xff00)
            func_06042dd0(0, 0, 0);
        break;
    }
}
