#include "ENT.H"
#include "ADDPIC.H"

/* load a picture: 64 x 64, 1 byte for a dot. once = only in video memory */
void func_06016e2c(int f, int once)
{
    short w;
    int p, x = 64, y = 64;

    
    p = func_06012f6c(1, x * y);
    func_0601601c(f, &w, 2);
    func_0601601c(f, p, x * y);
    add_pic(0, p, (char)w, 0, once != 0);
    if (once)
        func_06012f80(p);
}
