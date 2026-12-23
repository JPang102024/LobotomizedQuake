#include "PART.H"

/* add a plain line of text */
void func_0602fa7c(int x, int y, int a, int b)
{
    D_060c3270[D_0606b4b4].x = x << 16;
    D_060c3270[D_0606b4b4].y = y << 16;
    D_060c3270[D_0606b4b4].type = 7;
    D_060c3270[D_0606b4b4].f40 = b;
    D_060c3270[D_0606b4b4].f32 = a;
    D_0606b4b4++;
}
