extern void func_0601601c();

/* load a picture of w by h bytes; returns where it is */
int func_0603c964(int f, int *w, int *h)
{
    short a, b, c;
    int p;

    func_0601601c(f, &a, 2);
    func_0601601c(f, &b, 2);
    func_0601601c(f, &c, 2);
    *w = a;
    *h = b;
    p = func_06012f6c(0, *w * *h);
    func_0601601c(f, p, *w * *h);
    return p;
}
