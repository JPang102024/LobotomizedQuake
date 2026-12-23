extern int abs(int);
extern int D_0605bdd4, D_06074b70, D_06074cac;
extern int D_0605bdf4[3];

/* the Biosuit stops */
void func_0600aa40(void)
{
    int x, y, z;

    if (D_0605bdd4) {
        D_0605bdd4 = 0;
        x = D_0605bdf4[0] + 16;
        if (abs(x) <= 255) {
            y = D_0605bdf4[1] - 64;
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
    D_06074b70 = 0;
    D_06074cac = -1;
}
