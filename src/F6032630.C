extern int D_060648b8, D_06074c50, D_060648c0, D_0605bee4;
extern short D_060b0a40[];
extern char D_060648c4, D_0606b7a8;
extern const int D_06032454[];
extern struct { int pad[8]; int ammo[8]; } D_06074a40;
extern const struct { short a, b; } D_06032478[8];
extern unsigned short func_0601312c();
extern void func_060344f0(), func_0601df28(), func_0601d11c();
#define SHOW(n, k) func_0601d11c(D_06032454[n] + (k), D_06032478[n].a, D_06032478[n].b)

#define BOTH(n) SHOW(n, 1); SHOW(n, 0)

/* fire the weapon in hand, or change to another if it is out of ammunition */
void func_06032630(void)
{
    if (D_060648b8 > 7)
        return;
    if (D_060648b8 && D_06074a40.ammo[D_060648b8] <= 0) {
        func_060344f0(func_0600d5dc());
        return;
    }
    switch (D_060648b8) {
    case 2:
        if (D_06074a40.ammo[2] == 1) {
            func_060344f0(1);
            return;
        }
        break;
    case 4:
        if (D_06074a40.ammo[4] <= 1) {
            func_060344f0(func_0600d5dc());
            return;
        }
        break;
    }
    if (D_06074c50)
        func_0601df28(0, D_060b0a40[1] + 18);
    if (!D_060648c4)
        D_060648c0 = 0;
    D_060648c4 = 1;
    switch (D_060648b8) {
    case 0:
        if (func_0601312c() & 1)
            SHOW(0, 1);
        else
            SHOW(0, 2);
        break;
    case 1:
        BOTH(1);
        break;
    case 2:
        BOTH(2);
        break;
    case 3:
        D_0606b7a8 = 0;
        SHOW(3, 1);
        break;
    case 4:
        SHOW(4, 1);
        break;
    case 5:
        BOTH(5);
        break;
    case 6:
        BOTH(6);
        break;
    case 7:
        if (!D_0605bee4)
            func_0601df28(0, D_060b0a40[0] + 22);
        BOTH(7);
        break;
    }
    D_0605bee4 = 1;
}
