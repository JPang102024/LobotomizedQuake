extern int abs(int);
extern int D_0605bdcc, D_06074a24, D_06074b40;
extern int D_0605bdf4[3];

/* the Ring of Shadows stops */
void func_0600a7ec(void)
{
    int x, y, z;

    if (D_0605bdcc) {
        D_0605bdcc = 0;
        x = D_0605bdf4[0] - 48;
        if (abs(x) <= 255) {
            y = D_0605bdf4[1] - 48;
            if (abs(y) <= 255) {
                z = D_0605bdf4[2] - 48;
                if (abs(z) <= 255) {
                    D_0605bdf4[0] = x;
                    D_0605bdf4[1] = y;
                    D_0605bdf4[2] = z;
                }
            }
        }
    }
    D_06074a24 = 0;
    D_06074b40 = -1;
}
