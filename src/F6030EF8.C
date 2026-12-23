#include "PART.H"
extern int D_0606b4b8, D_0606b6fc, D_0606b700, D_0606b704, D_0606b708, D_0606b70c, D_0606b710, D_0606b714;
extern int D_0606b4bc[], D_0606b57c[];
extern int func_060125e0(), func_0602f364();
extern int func_06030c4c();

static __inline__ void text(int x, int y, int w, int str)
{
    D_060c3270[D_0606b4b4].x = x << 16;
    D_060c3270[D_0606b4b4].y = (y) << 16;
    D_060c3270[D_0606b4b4].f24 = w;
    D_060c3270[D_0606b4b4].type = 1;
    D_060c3270[D_0606b4b4].f40 = str;
    D_0606b4b4++;
}

static __inline__ void open(int w, int h, int *r, int n)
{
    int x, y;

    x = -w / 2;
    y = -h / 2;
    D_0606b70c = x;
    D_0606b710 = y;
    D_0606b704 = w;
    D_0606b700 = h;
    D_0606b708 = func_0602f364(D_0606b57c[0], D_0606b4bc[0], w, h, r, n);
}

/* open a w by h window with two centred lines of text */
void func_06030ef8(int a, int b, int w, int h)
{
    int r[6];

    w = (w + 7) & -8;
    r[0] = 0;
    r[1] = 0;
    r[2] = w;
    r[3] = h;
    r[4] = 5;
    r[5] = 0;
    D_0606b6fc = 0x40000;
    D_0606b4b4 = 0;
    D_0606b4b8 = -1;
    D_0606b708 = -1;
    D_0606b714 = func_060125e0(1);
    open(w, h, r, 1);
    text(-160, -h / 2 + 13, 320, a);
    text(-160, -h / 2 + 23, 320, b);
    func_06030c4c(-1, -1, 0);
}
