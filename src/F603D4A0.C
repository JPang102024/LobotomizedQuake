extern int D_060c3e00, D_060c7020[116], D_060c71f0;
extern void func_0601601c(), func_06034a8c(), func_06034b14(), func_06012f80();
extern char *func_06012f6c();

/* read the characters: img[] gets each one, pal[] the palettes among them; returns the number */
static __inline__ int load(int f, int *size, char **pal, char **img)
{
    char *buf, *p;
    int i, n;

    func_0601601c(f, size, 4);
    buf = func_06012f6c(0, *size);
    func_0601601c(f, buf, *size);
    n = 0;
    i = 0;
    p = buf;
    while (p < buf + *size) {
        img[i] = p + 4;
        p += *(int *)p + 12;
        if (*(int *)p & 1) {
            p += 4;
            pal[n++] = p;
            p += 32;
        } else
            p += 4;
        D_060c7020[i] = n;
        i++;
    }
    return i;
}

/* load the font: base is the first character number to use, returns the next free one */
int func_0603d4a0(int f, int base)
{
    char *pal[116], *img[116];
    int size;
    int i, count;

    D_060c3e00 = base;
    count = i;
    count = load(f, &size, pal, img);
    D_060c71f0 = count;
    for (i = 0; i < count; i++)
        func_06034a8c(base++, 8, ((int *)img[i])[0], ((int *)img[i])[1], img[i] + 8);
    for (i = 0; i < 115; i++)
        func_06034b14(i + 3, pal[i]);
    for (i = 0; i < 116; i++)
        D_060c7020[i] += 2;
    func_06012f80(img[0] - 4);
    return base;
}
