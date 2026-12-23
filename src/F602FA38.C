#include "PART.H"

/* add a text from the left, a dots wide */
void func_0602fa38(int x, int y, int a, int b, int c)
{
    D_060c3270[D_0606b4b4].x = x << 16;
    D_060c3270[D_0606b4b4].y = y << 16;
    D_060c3270[D_0606b4b4].f24 = a;
    D_060c3270[D_0606b4b4].type = 4;
    D_060c3270[D_0606b4b4].f40 = c;
    D_060c3270[D_0606b4b4].f32 = b;
    D_0606b4b4++;
}
