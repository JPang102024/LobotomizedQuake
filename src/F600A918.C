#include "ENT.H"
#include "PAD.H"
extern int abs(int);
extern int D_0605bdd8, D_0605bdf4[3], D_06074c50, D_06074bc8;
extern ent_t *D_06074a2c;
extern void func_0601833c();

static __inline__ int add_tint(int dx, int dy, int dz)
{
    int x, y, z;

    x = D_0605bdf4[0] + dx;
    if (abs(x) > 255)
        return 0;
    y = D_0605bdf4[1] + dy;
    if (abs(y) > 255)
        return 0;
    z = D_0605bdf4[2] + dz;
    if (abs(z) > 255)
        return 0;
    D_0605bdf4[0] = x;
    D_0605bdf4[1] = y;
    D_0605bdf4[2] = z;
    return 1;
}

/* the Quad Damage stops */
void func_0600a918(void)
{
    if (D_0605bdd8) {
        D_0605bdd8 = 0;
        add_tint(16, 16, -64);
        func_0601833c(D_06074a2c->info);
    }
    D_06074c50 = 0;
    D_06074bc8 = -1;
}
