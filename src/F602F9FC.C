#include "PART.H"
extern int D_0606b4b8;

/* add a saved game to the page */
void func_0602f9fc(int x, int y, int a)
{
    D_060c3270[D_0606b4b4].x = x << 16;
    D_060c3270[D_0606b4b4].y = y << 16;
    D_060c3270[D_0606b4b4].f36 = a;
    D_060c3270[D_0606b4b4].f32 = a;
    D_060c3270[D_0606b4b4].type = 6;
    if (D_0606b4b8 == -1)
        D_0606b4b8 = D_0606b4b4;
    D_0606b4b4++;
}
