#include "ENT.H"
#include "ADDPIC.H"

/* load a packed picture (kind 1) */
void func_06016fbc(int f, int once)
{
    short hd[2];
    int p;

    func_0601601c(f, &hd[0], 2);
    func_0601601c(f, &hd[1], 2);
    p = func_06012f6c(0, hd[1]);
    func_0601601c(f, p, hd[1]);
    add_pic(1, p, 0, 0, once ? 3 : 2);
    if (once)
        func_06012f80(p);
}
