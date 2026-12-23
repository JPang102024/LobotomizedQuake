#include "ENT.H"
#include "ADDPIC.H"

/* load a packed picture of half size (kind 4) */
void func_06017164(int f, int once)
{
    short w, n;
    int p;

    func_0601601c(f, &w, 2);
    func_0601601c(f, &n, 2);
    p = func_06012f6c(0, n);
    func_0601601c(f, p, n);
    add_pic(4, p, 0, 0, once ? 3 : 2);
    if (once)
        func_06012f80(p);
}
