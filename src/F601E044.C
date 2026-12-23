extern void func_0601df64(), func_0601dd70();

/* play sound c so that it seems to come from place b; not if that is too far away */
void func_0601e044(int a, int b, int c)
{
    int n, v;

    func_0601df64(b, &n, &v);
    if (n <= 255)
        func_0601dd70(a, c, n, v);
}
