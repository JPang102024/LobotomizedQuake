extern int D_06063d88, D_06063d64;
extern short D_06069252, D_06069250, D_0606924e, D_0606924c, D_060a0180, D_060847c0, D_06085778, D_060a1138;
extern void func_0601a7b4(), func_06018378();
#define FTCSR (*(volatile char *)0xfffffe11)

/* Wait until the second processor has drawn its walls, and share the work better next time. Then put the
   walls and things together, and note which part of the screen was used. */
void func_0601b484(void)
{
    int i;

    /* i counts how long it had to wait */
    for (i = 0; !(FTCSR & 128); i++)
        ;
    FTCSR = 0;
    /* waited long: give the other processor one sector less, else one more */
    if (i > 100)
        if (D_06063d88 > 0)
            D_06063d88--;
    if (i <= 99 && D_06063d88 <= 49)
        D_06063d88++;
    func_0601a7b4();
    func_06018378();
    /* the part of the screen that was drawn, not larger than the screen */
    if (D_06069252 < D_060a0180)
        D_060a0180 = D_06069252;
    if (D_06069250 < D_060847c0)
        D_060847c0 = D_06069250;
    if (D_0606924e > D_06085778)
        D_06085778 = D_0606924e;
    if (D_0606924c > D_060a1138)
        D_060a1138 = D_0606924c;
    if (D_060a0180 < -160)
        D_060a0180 = -160;
    if (D_060847c0 < -110)
        D_060847c0 = -110;
    if (D_06085778 > 160)
        D_06085778 = 160;
    if (D_060a1138 > D_06063d64)
        D_060a1138 = D_06063d64;
}
