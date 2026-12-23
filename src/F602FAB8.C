#include "PART.H"

/* add a centred text */
void func_0602fab8(int x, int y, int a, int b)
{
    D_060c3270[D_0606b4b4].x = x << 16;
    D_060c3270[D_0606b4b4].y = y << 16;
    D_060c3270[D_0606b4b4].f24 = a;
    D_060c3270[D_0606b4b4].type = 1;
    D_060c3270[D_0606b4b4].f40 = b;
    D_0606b4b4++;
}
