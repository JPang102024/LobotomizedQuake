extern int abs(int);
extern int D_0605bdc4, D_0605bddc[3], D_0605be00[3];
extern short D_060b0a40;
extern void func_0601df28();

static __inline__ int set_tint(int x, int y, int z)
{
    if (abs(x) > 255)
        return 0;
    if (abs(y) > 255)
        return 0;
    if (abs(z) > 255)
        return 0;
    D_0605bddc[0] = x;
    D_0605bddc[1] = y;
    D_0605bddc[2] = z;
    return 1;
}

static __inline__ void fade_tint(int x, int y, int z, int step)
{
    if (set_tint(x, y, z)) {
        D_0605be00[0] = step;
        D_0605be00[1] = step;
        D_0605be00[2] = step;
    }
}

/* take control away for v refreshes, with a sound and a blue screen */
void func_0600e3ec(int v)
{
    D_0605bdc4 = v;
    func_0601df28(0, D_060b0a40);
    fade_tint(D_0605bddc[0], D_0605bddc[1], 127, 4);
}
