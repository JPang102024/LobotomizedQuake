extern struct { int pad[9]; int ammo[8]; } D_06074a40;
extern void func_0603d618();

/* draw the four ammo counts */
void func_0600c698(void)
{
    short x[4];
    char buf[4], *p;
    int i, off, n;

    x[0] = -143;
    x[1] = -94;
    x[2] = -47;
    x[3] = 2;
    for (i = 0; i < 4; i++) {
        off = i * 2;
        n = D_06074a40.ammo[off];
        off = 0;
        if (n <= 99)
            off = 8;
        if (n <= 9)
            off += 8;
        if (n < 0)
            n = 0;
        func_06043fd4(buf, "%d", n);
        for (p = buf; *p; p++)
            *p += 20;
        func_0603d618(x[i] + off, 64, buf, 7, 0);
    }
}
