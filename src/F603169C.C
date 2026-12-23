extern int abs(int);
typedef struct { int f0, x, y; short x0, y0, x1, y1, xs, ys; int w, pad[4]; } item_t;
extern item_t D_060c3270[];
extern int D_0606b4b4, D_0606b4b8;
extern void func_06034b44(), func_06035680(), func_06035514(), func_0602fc0c(), func_06035cb8();
extern void func_0604bfc4(), func_0603de80();

/* slide the menu items into place */
void func_0603169c(void)
{
    int t, i;

    for (t = 0; t <= 0xffff; t += 0x800) {
        for (i = 0; i < D_0606b4b4; i++) {
            D_060c3270[i].x = func_06012d68(t, D_060c3270[i].x0 << 16, D_060c3270[i].x1 << 16, 0, D_060c3270[i].xs);
            D_060c3270[i].y = func_06012d68(t, D_060c3270[i].y0 << 16, D_060c3270[i].y1 << 16, 0, D_060c3270[i].ys);
            if (D_060c3270[i].f0 == 0)
                D_060c3270[i].w = abs((D_060c3270[i].x >> 16) * 2);
        }
        func_06034b44();
        func_06035680();
        func_06035514(160, 120);
        func_0602fc0c(D_0606b4b8, 0);
        func_06035cb8();
        func_0604bfc4();
        func_0603de80();
    }
    for (i = 0; i < D_0606b4b4; i++) {
        D_060c3270[i].x = D_060c3270[i].x1 << 16;
        D_060c3270[i].y = D_060c3270[i].y1 << 16;
    }
}
