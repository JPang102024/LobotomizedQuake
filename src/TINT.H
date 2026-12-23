/* screen tint (VDP2 colour offset): D_0605bdf4 = target r,g,b, each within -255..255 */
extern int abs(int);
extern int D_0605bdf4[3];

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
