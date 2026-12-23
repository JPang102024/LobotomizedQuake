typedef struct { int type, x, y, f12, f16, f20, w, h, f32, f36, str; } item_t;
extern int D_0606b4b4;
extern item_t D_060c3270[];

/* centre the text items */
void func_0602f1e8(void)
{
    int i;

    for (i = 0; i < D_0606b4b4; i++) {
        if (D_060c3270[i].type == 5)
            D_060c3270[i].x = -(func_0601259c(2, D_060c3270[i].str) / 2) << 16;
    }
}
