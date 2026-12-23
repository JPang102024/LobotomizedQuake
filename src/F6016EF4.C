#include "ENT.H"
#include "ADDPIC.H"

/* load a picture: 32 x 32, 1 byte for a dot */
void func_06016ef4(int f, int once)
{
    short w;
    int p, x = 32, y = 32;

    
    p = func_06012f6c(1, x * y);
    func_0601601c(f, &w, 2);
    func_0601601c(f, p, x * y);
    add_pic(3, p, (char)w, 0, once != 0);
    if (once)
        func_06012f80(p);
}
