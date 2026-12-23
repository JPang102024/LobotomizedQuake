extern int D_06069e8c, D_06069e9c;
extern int D_06069e0c[8][4];

/* weapon pictures: add number a, at (b, c), to the queue of 8 */
void func_0601d11c(int a, int b, int c)
{
    int i = (D_06069e8c + 1) & 7;

    D_06069e8c = i;
    D_06069e0c[i][0] = a;
    D_06069e0c[i][2] = b;
    D_06069e0c[i][3] = c;
    D_06069e0c[i][1] = -1;
    D_06069e9c = 0;
}
