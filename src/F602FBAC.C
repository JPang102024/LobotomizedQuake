#include "PART.H"
extern int D_0606b4b8;

/* add a line that can be chosen */
void func_0602fbac(int a, int x, int y, int b)
{
    D_060c3270[D_0606b4b4].x = x << 16;
    D_060c3270[D_0606b4b4].y = y << 16;
    D_060c3270[D_0606b4b4].f36 = a;
    D_060c3270[D_0606b4b4].f24 = 0;
    D_060c3270[D_0606b4b4].f28 = 0;
    D_060c3270[D_0606b4b4].type = 5;
    D_060c3270[D_0606b4b4].f40 = b;
    if (D_0606b4b8 == -1)
        D_0606b4b8 = D_0606b4b4;
    D_0606b4b4++;
}
