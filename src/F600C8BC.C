extern int D_06074a40[], D_06074be0[], D_06074a24, D_06074c50, D_06074c60;
extern char D_0600c694[];
extern void func_0603d618();

static __inline__ int clip(int n)
{
    if (n < 0)
        return 0;
    return n;
}

/* draw health and the face */
void func_0600c8bc(void)
{
    unsigned char buf[12], *p;
    int n, x, add, m;

    n = D_06074a40[4];
    x = -21;
    if (n <= 99)
        x = 2;
    if (n <= 9)
        x += 23;
    m = clip(n);
    func_06043fd4(buf, D_0600c694, m);
    add = 0;
    if (m <= 25)
        add = 10;
    for (p = buf; *p; p++)
        *p += add;
    func_0603d618(x, 87, buf, 23, 0);
    if (D_06074a24)
        buf[0] = 131;
    else if (D_06074c50)
        buf[0] = 130;
    else if (D_06074c60)
        buf[0] = 132;
    else {
        if (D_06074a40[4] <= 14)
            buf[0] = 128;
        else if (D_06074a40[4] <= 29)
            buf[0] = 126;
        else if (D_06074a40[4] <= 44)
            buf[0] = 124;
        else if (D_06074a40[4] <= 69)
            buf[0] = 122;
        else
            buf[0] = 120;
        if (D_06074be0[4] > D_06074a40[4])
            buf[0]++;
    }
    D_06074be0[4] = D_06074a40[4];
    buf[1] = 0;
    func_0603d618(-52, 87, buf, 0, 64);
}
