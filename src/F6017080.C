#include "ENT.H"
#include "ADDPIC.H"

/* load a packed picture that uses colours b (kind 1, or 4 = half size) */
void func_06017080(int f, int flags)
{
    short a, b, n;
    int p;

    func_0601601c(f, &a, 2);
    func_0601601c(f, &b, 2);
    func_0601601c(f, &n, 2);
    p = func_06012f6c(0, n);
    func_0601601c(f, p, n);
    if (flags & 4)
        add_pic(4, p, 0, (char)b, 4);
    else
        add_pic(1, p, 0, (char)b, 4);
}
