extern int D_06074a40[], D_06074c60;
extern char D_0600c694[];
extern void func_0603d618();

static __inline__ void icon(unsigned char *buf, int c)
{
    buf[0] = c;
    buf[1] = 0;
    func_0603d618(-152, 87, buf, 0, 64);
}

/* draw the armour icon and count */
void func_0600c9d0(void)
{
    unsigned char buf[4], *p;
    int n, x, add, k = 0;

    if (D_06074c60) {
        buf[0] = 115;
        buf[1] = 0;
        func_0603d618(-152, 87, buf, 0, 64);
        n = 666;
    } else {
        if (D_06074a40[5] == 0)
            goto num;
        if (D_06074a40[5] == 30)
            ;
        else if (D_06074a40[5] == 60)
            k = 1;
        else if (D_06074a40[5] == 80)
            k = 2;
        else
            return;
        buf[0] = k + 112;
        buf[1] = 0;
        func_0603d618(-152, 87, buf, 0, 64);
    num:
        n = D_06074a40[6];
    }
    x = -128;
    if (n <= 99)
        x = -105;
    if (n <= 9)
        x += 23;
    if (n < 0)
        n = 0;
    func_06043fd4(buf, D_0600c694, n);
    add = D_06074c60 || n <= 10 ? 10 : 0;
    for (p = buf; *p; p++)
        *p += add;
    func_0603d618(x, 87, buf, 23, 0);
}
