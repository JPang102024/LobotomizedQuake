typedef struct {
    int type, x, y;
    short sx, sy, ox, oy, a, b;   /* +0x0c .. +0x16 */
    char pad[20];
} part_t;   /* 44 bytes */
extern int D_0606b4b4;
extern part_t D_060c3270[];

/* the parts of the page stay where they are */
void func_0603163c(void)
{
    int i;

    for (i = 0; i < D_0606b4b4; i++) {
        D_060c3270[i].sx = D_060c3270[i].x >> 16;
        D_060c3270[i].sy = D_060c3270[i].y >> 16;
        D_060c3270[i].ox = D_060c3270[i].x >> 16;
        D_060c3270[i].oy = D_060c3270[i].y >> 16;
        D_060c3270[i].a = 0;
        D_060c3270[i].b = 0;
    }
}
