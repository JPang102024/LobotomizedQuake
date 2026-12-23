#include "PAD.H"
extern int D_06061bd4;
extern volatile unsigned short D_06074856;
extern char D_060128f4[];               /* "%d" */
extern void func_0603ddc8(), func_0604bef4(), func_06034b44(), func_06035680(), func_06035514(), func_060121a4(), func_06035cb8(), func_0603de80();

/* show a message until the button changes state */
void func_06012b64(char *msg)
{
    int pad;

    func_0603ddc8(1);
    func_0604bef4(0x8000, 0, 0, 319, 239);
    for (;;) {
        func_06034b44();
        func_06035680();
        func_06035514(0, 0);
        func_060121a4(10, 100, 0, msg);
        func_06035cb8();
        func_0603de80();
        pad = D_06074856;
        if ((D_06061bd4 && !(pad & 0x400)) || (!D_06061bd4 && !(pad & 0x100))) {
            D_06061bd4 = !D_06061bd4;
            return;
        }
    }
}

/* append the number x, which has n binary places, to s in decimal */
char *func_06012c2c(char *s, int x, int n)
{
    char buf[80];
    int frac, div;

    if (x < 0) {
        func_06044234(s, "-");
        x = -x;
    }
    func_06043fd4(buf, D_060128f4, x >> n);
    func_06044234(s, buf);
    frac = 0;
    n--;
    for (div = 2; n >= 0; n--) {
        if ((x >> n) & 1)
            frac += 1000000000 / div;
        div += div;
    }
    func_06044234(s, ".");
    func_06043fd4(buf, D_060128f4, frac);
    for (n = 9 - func_06044028(buf); n > 0; n--)
        func_06044234(s, "0");
    func_06044234(s, buf);
    return s;
}
MORE_FOLLOWS
