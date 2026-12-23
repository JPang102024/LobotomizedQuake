extern char D_06065f74[][256], D_06066274[];
extern short D_06065974[][256];
extern char *D_06060b70[];
extern unsigned char *D_06060b80[];
extern void func_06034a8c(), func_06034b14();

/* load the fonts picked by mask; base is the first picture number to use, returns the next free one */
int func_06011e20(int base, int mask)
{
    char buf[1024];
    int f, i, k, n, x, y, w, h, a, b;

    for (f = 0; D_06060b70[f]; f++) {
        i = mask & 1;
        mask >>= 1;
        if (!i)
            continue;
        D_06066274[f] = D_06060b70[f][1];
        h = D_06066274[f];
        func_06034b14(f, D_06060b70[f] + 2);
        for (i = 0; i < 256; i++)
            D_06065f74[f][i] = D_06060b70[f][i + 34];
        n = 0;
        for (i = 0; i < 256; i++) {
            if (!D_06065f74[f][i])
                D_06065974[f][i] = -1;
            else {
                k = 0;
                w = (D_06065f74[f][i] + 7) & ~7;
                for (y = 0; y < h; y++) {
                    for (x = 0; x < (D_06065f74[f][i] + 1) >> 1; x++)
                        buf[k++] = D_06060b70[f][290 + n++];
                    for (; x < w >> 1; x++)
                        buf[k++] = 0;
                }
                func_06034a8c(base, 8, w, h, buf);
                D_06065974[f][i] = base++;
            }
        }
        for (i = 97; i < 123; i++)
            if (D_06065974[f][i] == -1) {
                D_06065974[f][i] = D_06065974[f][i - 32];
                D_06065f74[f][i] = D_06065f74[f][i - 32];
            }
        for (i = 0; D_06060b80[i]; i++) {
            a = D_06060b80[i][0];
            b = D_06060b80[i][1];
            if (D_06065974[f][a] == -1 && D_06065974[f][b] != -1) {
                D_06065974[f][a] = D_06065974[f][b];
                D_06065f74[f][a] = D_06065f74[f][b];
            }
            if (D_06065974[f][b] == -1 && D_06065974[f][a] != -1) {
                D_06065974[f][b] = D_06065974[f][a];
                D_06065f74[f][b] = D_06065f74[f][a];
            }
        }
    }
    return base;
}
