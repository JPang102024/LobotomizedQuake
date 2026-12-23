extern void func_0601601c();
extern int D_060c7020[];

/* load a set of pictures, some with colours of their own; returns how many */
int func_0603d40c(int f, char **pal, char **pix)
{
    int n, i, k;
    char *base, *p;

    func_0601601c(f, &n, 4);
    base = (char *)func_06012f6c(0, n);
    func_0601601c(f, base, n);
    k = 0;
    i = 0;
    p = base;
    while (p < base + n) {
        pix[i] = p + 4;
        p += *(int *)p + 12;
        if (*(int *)p & 1) {
            p += 4;
            pal[k] = p;
            p += 32;
            k++;
        } else
            p += 4;
        D_060c7020[i] = k;
        i++;
    }
    return i;
}
