#include "PART.H"

static __inline__ void add(int x, int y, int w, int str)
{
    D_060c3270[D_0606b4b4].x = x << 16;
    D_060c3270[D_0606b4b4].y = y << 16;
    D_060c3270[D_0606b4b4].f24 = w;
    D_060c3270[D_0606b4b4].type = 1;
    D_060c3270[D_0606b4b4].f40 = str;
    D_0606b4b4++;
}

/* add a text item centred in a field of width w */
void func_0602faf4(int x, int y, int w, int str)
{


add((x + (w - func_0601259c(1, str)) / 2), y, w, str);
}
