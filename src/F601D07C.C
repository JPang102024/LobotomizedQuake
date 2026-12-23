extern char *D_060b0a2c, *D_060b0a08, *D_060b09fc;
extern void func_0601601c();

/* load the tables for the weapon pictures */
int func_0601d07c(int f)
{
    int n, a, b;
    int *p;
    char *q;

    func_0601601c(f, &n, 4);
    p = (int *)func_06012f6c(0, n);
    func_0601601c(f, p, n);
    a = p[1];
    b = p[2];
    D_060b0a2c = q = (char *)(p + 3);
    D_060b0a08 = q + a * 8;
    D_060b09fc = D_060b0a08 + b * 8;
    return 1;
}
