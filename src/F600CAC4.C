extern struct { int pad[8]; int ammo[19]; char f108, f109, f110, gun; } D_06074a40;
extern unsigned char D_06074aaf;
extern char D_0600c694[];
extern void func_0603d618();

static __inline__ char gun(void)
{
    switch ((char)D_06074aaf) {
    case 1: case 2: return 116;
    case 3: case 4: return 117;
    case 5: case 6: return 118;
    case 7: return 119;
    }
    return 0;
}

/* draw the ammo icon and count */
void func_0600cac4(void)
{
    volatile unsigned char buf[12], *p;

    int n, x, add;

    buf[0] = gun();
    if (buf[0]) {
        buf[1] = 0;
        func_0603d618(54, 87, buf, 0, 64);
    }
    n = D_06074a40.ammo[D_06074a40.gun];
    x = 80;
    if (n <= 99)
        x = 103;
    if (n <= 9)
        x += 23;
    if (n < 0)
        n = 0;
    func_06043fd4(buf, D_0600c694, n);
    add = 0;
    if (n <= 10)
        add = 10;
    for (p = buf; *p; p++)
        *p += add;
    func_0603d618(x, 87, buf, 23, 0);
}
