extern int D_060648b8, D_060648bc, D_06074c80[], D_06063d64, D_06064bbc, D_0606b798[2], D_060648dc, D_060648d8;
extern char D_06074aaf, D_060648c4, D_06061bf0[];
extern unsigned short D_06074856, D_06061be0[];
extern const int D_06032454[];
extern const struct { short a, b; } D_06032478[8];
extern void func_0601d11c(), func_0603255c(), func_0603409c(), func_06034164(), func_0601d4fc(), func_06032990();
#define SHOW(n, k) func_0601d11c(D_06032454[n] + (k), D_06032478[n].a, D_06032478[n].b)

static __inline__ int busy(void)
{
    if (!D_060648dc)
        return 0;
    return 1;
}

/* not zero while the fire button is up (buttons read 0 while down) */
static __inline__ unsigned short fire(void)
{
    return D_06074856 & D_06061be0[D_06061bf0[0]];
}

/* draw and animate the weapon in the player's hands, n steps */
void func_06034238(int n)
{
    int i, y, r;

    if (!n)
        return;
    for (i = 0; i < n; i++) {
        if (D_060648bc) {
            D_06074c80[1] -= 0x4000;
            D_060648bc--;
        }
        func_0603255c();
        y = D_06063d64 - 62;
        if (D_060648b8 == 6 && D_06064bbc)
            r = 0;
        else
            r = func_0601d1b8((D_0606b798[0] + 0x8000) >> 16, ((D_0606b798[1] + 0x8000) >> 16) + y, 0, i == n - 1);
        if (func_0601d194()) {
            if (D_06074aaf != D_060648b8 || !busy()) {
                if (D_060648b8 <= 7)
                    func_0603409c();
                func_0601d11c(-2, 0, 0);
            }
        }
        if (func_0601d17c() == D_06032454[D_06074aaf])
            D_060648c4 = 0;
        if (func_0601d17c() == -2) {
            if (D_060648d8++ > 15) {
                D_060648d8 = 0;
                D_060648b8 = D_06074aaf;
                if (busy())
                    func_06034164();
            }
        }
        if (D_060648b8 == 0) {
            if ((func_0601d17c() == D_06032454[0] + 2 || func_0601d17c() == D_06032454[0] + 1)
                && func_0601d164() <= 1 && fire())
                SHOW(0, 0);
        }
        if (D_060648b8 == 3) {
            if (func_0601d17c() == D_06032454[3] + 1 && func_0601d164() <= 1 && fire()) {
                func_0601d4fc();
                SHOW(3, 0);
            }
        }
        if (D_060648b8 == 4) {
            if (func_0601d17c() == D_06032454[4] + 1 && func_0601d164() <= 1 && fire()) {
                func_0601d4fc();
                SHOW(4, 0);
            }
        }
        if (r)
            func_06032990();
    }
}
