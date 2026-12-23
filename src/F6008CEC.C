extern int abs(int);
extern int D_0605be00[3], D_0605bdf4[3];

/* the same, and how fast (d) */
void func_06008cec(int a, int b, int c, int d)
{
    D_0605be00[0] = d;
    D_0605be00[1] = d;
    D_0605be00[2] = d;
    if (abs(a) <= 255 && abs(b) <= 255 && abs(c) <= 255) {
        D_0605bdf4[0] = a;
        D_0605bdf4[1] = b;
        D_0605bdf4[2] = c;
    }
}
