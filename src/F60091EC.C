extern char D_06065838[], D_06065660[];
extern int D_06065878;
extern int func_06013018(), func_0604b710();
extern void func_06012434(int, int, int, unsigned short, unsigned short, char *);
#define RGB(r, g, b) (0x8000 | ((b) << 10) | ((g) << 5) | (r))

/* draw the pulsing on-screen message, one line at a time, and count its time down */
void func_060091ec(int dt)
{
    char *s = D_06065838;
    int v, a, b, i;
    short p[2];

    if (s) {
        v = func_0604b710(func_06013018(D_06065878 << 20)) >> 13;
        a = v + 15;
        b = 15 - v;
        p[0] = -150;
        p[1] = -100;
        i = 0;
        do {
            D_06065660[i++] = *s;
            if (*s == 10 || !*s) {
                D_06065660[i - 1] = 0;
                if (p[0])
                    func_06012434(p[0], p[1], 1, RGB(a, a, a), RGB(b, b, b), D_06065660);
                i = 0;
            }
            if (!*s)
                break;
            s++;
        } while (1);
        D_06065878 -= dt;
        if (D_06065878 <= 0) {
            D_06065838[0] = 0;
            D_06065878 = 0;
        }
    }
}
