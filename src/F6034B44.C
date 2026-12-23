extern int D_0606b7b8, D_0606b7d4, D_0606b7d8;
extern int D_0606b7c0[2], D_0606b7c8[2];
extern int D_0606e9f0, D_0606e9f8, D_0606e9ec, D_0606e9f4;

/* flip VDP1 buffers */
void func_06034b44(void)
{
    D_0606b7b8 = !D_0606b7b8;
    D_0606b7d4 = D_0606b7c0[D_0606b7b8];
    D_0606b7d8 = D_0606b7c8[D_0606b7b8];
    D_0606e9f0 = 0;
    D_0606e9f8 = 0;
    D_0606e9ec = 0;
    D_0606e9f4 = 0;
}
