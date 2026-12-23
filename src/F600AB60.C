extern int abs(int);
extern int D_0605bdd0, D_06074c60, D_06074b6c;
extern int D_0605bdf4[3];

/* the Pentagram of Protection stops */
void func_0600ab60(void)
{
    int x, y, z;

    if (D_0605bdd0) {
        D_0605bdd0 = 0;
        x = D_0605bdf4[0] - 64;
        if (abs(x) <= 255) {
            y = D_0605bdf4[1] + 16;
            if (abs(y) <= 255) {
                z = D_0605bdf4[2] + 16;
                if (abs(z) <= 255) {
                    D_0605bdf4[0] = x;
                    D_0605bdf4[1] = y;
                    D_0605bdf4[2] = z;
                }
            }
        }
    }
    D_06074c60 = 0;
    D_06074b6c = -1;
}
