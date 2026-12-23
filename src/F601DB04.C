extern int D_06069f80, D_060b1260;
extern short D_060b1270[269];
extern void func_0601601c(), func_0601d9ac();

/* load the level's sounds; D_060b1270 = the first sound of each kind of thing */
void func_0601db04(int f)
{
    int n, i;
    int base = D_06069f80;

    D_060b1260 = base;
    func_0601601c(f, &n, 4);
    func_0601601c(f, D_060b1270, 538);
    func_0601601c(f, &n, 4);
    for (i = 0; i < n; i++)
        func_0601d9ac(f);
    for (i = 0; i < 269; i++)
        D_060b1270[i] += base;
}
