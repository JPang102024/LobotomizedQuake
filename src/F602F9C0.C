#include "PART.H"

/* add a box to the page */
void func_0602f9c0(int x, int y, int a, int b, int c)
{
    D_060c3270[D_0606b4b4].x = x << 16;
    D_060c3270[D_0606b4b4].y = y << 16;
    D_060c3270[D_0606b4b4].f24 = a;
    D_060c3270[D_0606b4b4].f28 = b;
    D_060c3270[D_0606b4b4].f32 = c;
    D_060c3270[D_0606b4b4].type = 0;
    D_0606b4b4++;
}
