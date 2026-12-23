extern char D_06074ab0[], D_060656e0[];
extern int D_06074bd0;
extern void func_06012434();
#define RGB(r, g, b) (unsigned short)(0x8000 | ((b) << 10) | ((g) << 5) | (r))

/* draw the centre-screen message, pulsing */
void func_06009b64(int dt)
{
    struct { short x, y; } pt;
    int n, hi, lo, v;
    char *p;

    if (D_06074ab0) {
        v = func_0604b710(func_06013018(D_06074bd0 << 20)) >> 13;
        hi = v + 15;
        lo = 15 - v;
        pt.y = -20;
        p = D_06074ab0;
        do {
            if (*p == '\n')
                pt.y -= 8;
        if (*p == 0) break;
p++;
} while (1);
        n = 0;
        p = D_06074ab0;
        do {
            D_060656e0[n++] = *p;
            if (*p == '\n' || *p == 0) {
                D_060656e0[n - 1] = 0;
                pt.x = -func_0601259c(1, D_060656e0) / 2;
                if (pt.x)
                    func_06012434(pt.x, pt.y, 1, RGB(hi, hi, hi), RGB(lo, lo, lo), D_060656e0);
                pt.y += 8;
                n = 0;
            }
        if (*p == 0) break;
p++;
} while (1);
        D_06074bd0 -= dt;
        if (D_06074bd0 <= 0) {
            D_06074ab0[0] = 0;
            D_06074bd0 = 0;
        }
    }
}
