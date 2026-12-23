extern unsigned int D_0606b7d4, D_0606e9ec, D_0606b7b8, D_0606e9e4;
extern unsigned int D_0606b7c0[];

/* how many commands are in the drawing list now */
int func_06035e30(void)
{
    int a = (D_0606b7d4 >> 5) + D_0606e9ec;
    int b = (D_0606b7c0[D_0606b7b8] >> 5) + D_0606e9e4 - 1;

    if (a > b)
        a = b;
    return a;
}
