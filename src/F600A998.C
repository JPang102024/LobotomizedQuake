#include "TINT.H"
extern int D_0605bdd4, D_06074b70, D_06074cac;
extern short D_060b0a40[];
extern void func_0601df28(), func_06009d00();

/* pick up the Biosuit: 900 steps (30 seconds) */
void func_0600a9ac(void)
{
    if (D_0605bdd4 == 0) {
        D_0605bdd4 = 1;
        add_tint(-16, 64, -16);
        func_0601df28(0, D_060b0a40[1] + 14);
        func_06009d00("You got the Biosuit");
    }
    D_06074b70 = 900;
    D_06074cac = -1;
}
