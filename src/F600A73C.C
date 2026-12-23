#include "TINT.H"
extern int D_0605bdcc, D_06074a24, D_06074b40;
extern short D_060b0a40[];
extern void func_0601df28(), func_06009d00();

/* pick up the Ring of Shadows: 900 steps (30 seconds) */
void func_0600a758(void)
{
    if (D_0605bdcc == 0) {
        D_0605bdcc = 1;
        add_tint(48, 48, 48);
        func_0601df28(0, D_060b0a40[1] + 9);
        func_06009d00("You got the Ring of Shadows");
    }
    D_06074a24 = 900;
    D_06074b40 = -1;
}
