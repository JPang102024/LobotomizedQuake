extern int D_06081410[];
extern void func_0601601c();

/* load the level's other blocks of data */
void func_06017680(int f)
{
    int n, len, i, p;

    func_0601601c(f, &n, 4);
    for (i = 0; i < n; i++) {
        func_0601601c(f, &len, 4);
        p = func_06012f6c(1, len);
        D_06081410[i] = p;
        func_0601601c(f, p, len);
    }
}

/* always 0 */
int func_060176e8(void)
{
    return 0;
}
