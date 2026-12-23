extern void func_0601601c(), func_0601d9ac();

/* load a list of sounds and the table of their numbers; returns how many */
int func_0601daa8(int f, short *tab, int cnt)
{
    int n, i;

    func_0601601c(f, &n, 4);
    func_0601601c(f, tab, cnt * 2);
    func_0601601c(f, &n, 4);
    for (i = 0; i < n; i++)
        func_0601d9ac(f);
    return n;
}
