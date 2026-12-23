extern int D_0605bde8[3], D_0605bddc[3], D_0605be00[3], D_0605bdf4[3], D_0606588c;
extern unsigned char D_06074b64;
extern int func_06012d04();
extern void func_0601d534(), func_06040054(int, int, short, short, short);
#define SQ(x) ((x) * (x))
#define CLAMP(x) ((x) < -255 ? -255 : (x) > 255 ? 255 : (x))

/* step the screen colour towards its target, and let a colour flash die away */
void func_06008d34(void)
{
    int i, d, r, g, b, done = 1;

    for (i = 0; i < 3; i++) {
        D_0605bde8[i] -= D_0605bde8[i] >> 2;
        if (abs(D_0605bde8[i]) <= 3)
            D_0605bde8[i] = 0;
        if (D_0605bddc[i] - D_0605be00[i] > D_0605bdf4[i])
            D_0605bddc[i] -= D_0605be00[i];
        else if (D_0605bddc[i] + D_0605be00[i] < D_0605bdf4[i])
            D_0605bddc[i] += D_0605be00[i];
        else {
            D_0605bddc[i] = D_0605bdf4[i];
            D_0605be00[i] = 3;
        }
        done &= D_0605bddc[i] == D_0605bdf4[i];
    }
    if (D_06074b64) {
        if (D_0606588c) {
            r = D_0605bddc[0] - D_0605bdf4[0];
            g = D_0605bddc[1] - D_0605bdf4[1];
            b = D_0605bddc[2] - D_0605bdf4[2];
            d = func_06012d04(SQ(r) + SQ(g) + SQ(b), 0) * 15 / D_0606588c;
            if (d < 0)
                d = 0;
            if (d > 15)
                d = 15;
            if (D_06074b64 & 4)
                d = 15 - d;
            func_0601d534(d);
        }
        if (D_06074b64 == 5)
            D_06074b64 = 0;
        else if (done)
            D_06074b64 |= 1;
    }
    func_06040054(0, 260, D_0605bddc[0], D_0605bddc[1], D_0605bddc[2]);
    func_06040054(1, 1, CLAMP(D_0605bddc[0] + D_0605bde8[0]), CLAMP(D_0605bddc[1] + D_0605bde8[1]), CLAMP(D_0605bddc[2] + D_0605bde8[2]));
}
