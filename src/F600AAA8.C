#include "TINT.H"
extern int D_0605bdd0, D_06074c60, D_06074b6c;
extern short D_060b0a40[];
extern void func_0601df28(), func_06009d00();

/* pick up the Pentagram of Protection: 900 steps (30 seconds) */
void func_0600aacc(void)
{
    if (D_0605bdd0 == 0) {
        D_0605bdd0 = 1;
        add_tint(64, -16, -16);
        func_0601df28(0, D_060b0a40[1] + 11);
        func_06009d00("You got the Pentagram of Protection");
    }
    D_06074c60 = 900;
    D_06074b6c = -1;
}
