extern int abs(int);
extern int D_0605bddc[3], D_0605bde8[3];
extern void func_06040054(int, int, short, short, short);

static __inline__ int set_tint(int r, int g, int b)
{
    if (abs(r) <= 255 && abs(g) <= 255 && abs(b) <= 255) {
        D_0605bddc[0] = r;
        D_0605bddc[1] = g;
        D_0605bddc[2] = b;
        return 1;
    }
    return 0;
}

#define clamp(a, b) (a + b < -255 ? -255 : a + b > 255 ? 255 : a + b)

/* set the colour of the screen, and send it to the hardware now */
void func_06008f84(int r, int g, int b)
{
    if (set_tint(r, g, b)) {
        func_06040054(0, 260, D_0605bddc[0], D_0605bddc[1], D_0605bddc[2]);
        func_06040054(1, 1, clamp(D_0605bddc[0], D_0605bde8[0]), clamp(D_0605bddc[1], D_0605bde8[1]),
                      clamp(D_0605bddc[2], D_0605bde8[2]));
    }
}
