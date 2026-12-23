#include "FIXED.H"
extern int abs(int);
extern int D_06065830, D_0605beb8, D_0605bebc;

/* bob/bounce spring for the view height */
void func_0600ad44(void)
{
    if (D_06065830) {
        if (D_0605beb8 > 0x1f0000 && abs(D_0605bebc) <= 0x7fff)
            return;
        D_0605beb8 += D_0605bebc;
        D_0605bebc += 0x4000;
        if (D_0605beb8 > 0x200000) {
            D_0605beb8 = 0x200000;
            D_0605bebc = -D_0605bebc >> 2;
        }
    } else {
        D_0605beb8 += D_0605bebc;
        D_0605bebc = FIXED_MUL(D_0605bebc - (D_0605beb8 >> 3), 0x9999);
        if (abs(D_0605bebc) > 0x1fff)
            return;
        if (abs(D_0605beb8) > 0x1fff)
            return;
        D_0605bebc = 0;
        D_0605beb8 = 0;
    }
}
