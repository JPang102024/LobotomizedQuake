#include "PART.H"
extern int D_0606b4b8;

/* add a button; the first one added is the chosen one */
void func_0602fb5c(int a, int x, int y, int b, int c, int d)
{
    D_060c3270[D_0606b4b4].x = x << 16;
    D_060c3270[D_0606b4b4].y = y << 16;
    D_060c3270[D_0606b4b4].f24 = b;
    D_060c3270[D_0606b4b4].f28 = c;
    D_060c3270[D_0606b4b4].f36 = a;
    D_060c3270[D_0606b4b4].type = 2;
    D_060c3270[D_0606b4b4].f40 = d;
    if (D_0606b4b8 == -1)
        D_0606b4b8 = D_0606b4b4;
    D_0606b4b4++;
}
