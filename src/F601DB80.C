extern void func_0601601c(), func_0601d9ac();

extern short D_060b0a40[];

static __inline__ int load_sounds(int f, short *tab, int cnt)
{
    int n, i;

    func_0601601c(f, &n, 4);
    func_0601601c(f, tab, cnt * 2);
    func_0601601c(f, &n, 4);
    for (i = 0; i < n; i++)
        func_0601d9ac(f);
    return n;
}

/* load the sounds that every level uses */
int func_0601db80(int f)
{
    return load_sounds(f, D_060b0a40, 8);
}
