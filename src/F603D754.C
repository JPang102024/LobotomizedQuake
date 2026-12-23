extern int D_060c3e04, D_060c7010, D_060c3e10[0xc80];
extern void func_0601601c(), func_06034a8c(), func_06034b14(), func_06012f80();

/* load the fonts; returns the next free picture number */
int func_0603d754(int f, int base)
{
    char *pal[80];
    int *pic[0xc80];
    int n, i, k, npal;
    char *p, *q, *end;
    int fl, num;

    npal = 0;
    D_060c3e04 = base;
    func_0601601c(f, &n, 4);
    p = (char *)func_06012f6c(0, n);
    func_0601601c(f, p, n);
    for (k = 0, q = p; q < p + n; k++) {
        pic[k] = (int *)(q + 4);
        q += *(int *)q + 12;
        if (*(int *)q & 1) {
            q += 4;
            pal[npal] = q;
            q += 32;
            npal++;
        } else
            q += 4;
        D_060c3e10[k] = npal;
    }
    num = k;
    D_060c7010 = num;
    for (i = 0; i < num; i++)
        func_06034a8c(base++, 8, pic[i][0], pic[i][1], pic[i] + 2);
    for (i = 0; i < npal; i++)
        func_06034b14(i + 118, pal[i]);
    for (i = 0; i < 0xc80; i++)
        D_060c3e10[i] += 117;
    if (num)
        func_06012f80((char *)pic[0] - 4);
    return base;
}
