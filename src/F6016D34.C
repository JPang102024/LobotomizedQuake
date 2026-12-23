typedef struct { short *rect; int b, c, d; } rec16_t;
extern rec16_t D_060815c0[];
extern int D_06069244, D_06069248, D_06063d64;
extern int D_06069234, D_06069238, D_0606923c, D_06069240;

/* set the clip window for box i placed at (x, y) */
void func_06016d34(int i, int x, int y)
{
    short *r = D_060815c0[i].rect;
    int y0, x0, x1, y1;

    D_06069244 = r[0] - x;
    D_06069248 = y1 = r[1] - y;
    y0 = y;
    x0 = x;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    x1 = r[2] + x - 1;
    y1 = r[3] + y - 1;
    if (x1 > 320)
        x1 = 320;
    if (y1 > D_06063d64 + 120)
        y1 = D_06063d64 + 120;
    D_06069234 = x0;
    D_06069238 = y0;
    D_0606923c = x1;
    D_06069240 = y1;
}
