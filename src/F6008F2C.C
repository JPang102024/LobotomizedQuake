extern int abs(int);
extern int D_0605bddc[3], D_0605be00[3];

/* the same, and how fast it dies away (d) */
int func_06008f2c(int a, int b, int c, int d)
{
    int ok;

    if (abs(a) <= 255 && abs(b) <= 255 && abs(c) <= 255) {
        D_0605bddc[0] = a;
        D_0605bddc[1] = b;
        D_0605bddc[2] = c;
        ok = 1;
    } else
        ok = 0;
    if (ok) {
        D_0605be00[0] = d;
        D_0605be00[1] = d;
        D_0605be00[2] = d;
        return 1;
    }
    return 0;
}
