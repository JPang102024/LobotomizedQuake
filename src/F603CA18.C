extern void func_0601601c();

/* load a list of images, each optionally preceded by a 256-colour palette */
int func_0603ca18(int f, char **pal, char **pix)
{
    int n, i;
    char *base, *p, *cur;

    func_0601601c(f, &n, 4);
    base = (char *)func_06012f6c(0, n);
    func_0601601c(f, base, n);
    i = 0;
    p = base;
    cur = 0;
    while (p < base + n) {
        pix[i] = p + 4;
        p += *(int *)p + 12;
        if (*(int *)p & 1) {
            p += 4;
            pal[i] = p;
            cur = p;
            p += 512;
        } else {
            p += 4;
            pal[i] = cur;
        }
        i++;
    }
    return i;
}
