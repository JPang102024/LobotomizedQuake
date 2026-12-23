extern void func_0601df64(), func_0601e0bc();

/* the sound that a makes comes from place b now */
void func_0601e084(int a, int b)
{
    int n, v;

    func_0601df64(b, &n, &v);
    if (n <= 255)
        func_0601e0bc(a, n, v);
}
