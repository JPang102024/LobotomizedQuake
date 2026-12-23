/* screen fades: tint moves from D_0605bddc to D_0605bdf4 by D_0605be00 per frame */
extern int abs(int);
extern int D_0605bddc[3], D_0605bdf4[3], D_0605be00[3], D_0606588c;

static __inline__ int set_target(int x, int y, int z)
{
    if (abs(x) > 255)
        return 0;
    if (abs(y) > 255)
        return 0;
    if (abs(z) > 255)
        return 0;
    D_0605bdf4[0] = x;
    D_0605bdf4[1] = y;
    D_0605bdf4[2] = z;
    return 1;
}

static __inline__ void set_step(int x, int y, int z)
{
    D_0605be00[0] = x;
    D_0605be00[1] = y;
    D_0605be00[2] = z;
}

static __inline__ int fade_dist(void)
{
    int dx = D_0605bddc[0] - D_0605bdf4[0];
    int dy = D_0605bddc[1] - D_0605bdf4[1];
    int dz = D_0605bddc[2] - D_0605bdf4[2];

    return func_06012d04(dx * dx + dy * dy + dz * dz, 0);
}
