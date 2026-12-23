extern char D_06067954[2048], *D_06068154;
extern int D_06068158, D_060813f8, D_060813fc, D_06081404;
extern unsigned D_06081400;
extern volatile unsigned D_06057388;
extern int func_0604ce7c(), func_0604d294();
extern void func_06034b44(), func_06035514(), func_06035cb8(), func_0604bfc4(), func_0603de80(), func_06043f48();
extern void func_060357c8(int, short, short *, int);

/* buffered read of n bytes from the open file; moves the loading bar */
void func_0601601c(int f, char *dst, int n)
{
    int avail, k, x;
    short p[8];

    while (n) {
        avail = 2048 - (D_06068154 - D_06067954);
        if (avail == 0) {
            func_0604ce7c(D_06068158, 1, D_06067954, 2048);
            if (D_060813fc) {
                D_06081404++;
                if (D_060813fc == 1 && D_06057388 > D_06081400) {
                    D_06081400 = D_06057388 + 2;
                    func_06034b44();
                    func_06035514(160, 120);
                    x = D_06081404 * 124 / D_060813f8;
                    p[0] = -62;
                    p[1] = 85;
                    p[2] = x - 62;
                    p[3] = 85;
                    p[4] = x - 62;
                    p[5] = 95;
                    p[6] = -62;
                    p[7] = 95;
                    func_060357c8(192, 0x801c, p, 0);
                    func_06035cb8();
                    func_0604bfc4();
                    func_0603de80();
                }
            }
            func_0604d294(D_06068158);
            D_06068154 = D_06067954;
            avail = 2048;
        }
        k = n;
        if (avail < n)
            k = avail;
        func_06043f48(dst, D_06068154, k);
        dst += k;
        n -= k;
        D_06068154 += k;
    }
}
