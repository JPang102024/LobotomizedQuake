extern int abs(int);
typedef struct { int type, x, y; char pad[12]; int w, h; char pad2[12]; } spr_t;   /* 44 bytes */
extern spr_t D_060c3270[];
extern int D_0606b4b4;

/* nearest selectable item from 'from' in direction (dx, dy); mode 1/2 = same column/row */
int func_06030af8(int from, int dx, int dy, int mode)
{
    int cx, cy, ox, oy, i, d, best, bestd, t, x0, y0;

    x0 = D_060c3270[from].x >> 16;
    y0 = D_060c3270[from].y >> 16;
    best = -1;
    bestd = 0x7fffffff;
    cx = x0 + (D_060c3270[from].w >> 1);
    cy = y0 + (D_060c3270[from].h >> 1);
    for (i = 0; i < D_0606b4b4; i++) {
        t = D_060c3270[i].type;
        if (t != 2 && t != 5 && t != 6)
            continue;
        ox = (D_060c3270[i].x >> 16) + (D_060c3270[i].w >> 1);
        oy = (D_060c3270[i].y >> 16) + (D_060c3270[i].h >> 1);
        if ((ox - cx) * dx + (oy - cy) * dy <= 0)
            continue;
        d = 0;
        if (mode == 0) {
            d += abs(ox - cx);
            d += abs(oy - cy);
            if (ox * dy == cx * dy && oy * dx == cy * dx)
                d += -10000;
        }
        if (mode == 1) {
            d += abs(ox - cx);
            if (ox * dy == cx * dy)
                d += -10000;
        }
        if (mode == 2) {
            d += abs(oy - cy);
            if (oy * dx == cy * dx)
                d += -10000;
        }
        if (d < bestd) {
            best = i;
            bestd = d;
        }
    }
    if (best == -1)
        return from;
    return best;
}
