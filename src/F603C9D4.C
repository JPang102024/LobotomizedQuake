extern void func_0601601c(), func_06012f80();

/* read a block from the file and throw it away */
void func_0603c9d4(int f)
{
    int n, p;

    func_0601601c(f, &n, 4);
    p = func_06012f6c(0, n);
    func_0601601c(f, p, n);
    func_06012f80(p);
}
