#include "ENT.H"
#include "TINT.H"
extern int D_0605bdd8, D_06074c50, D_06074bc8;
extern short D_060b0a40[];
extern ent_t *D_06074a2c;
extern void func_0601df28(), func_06009d00(), func_06018288();

/* pick up the Quad Damage: 900 steps (30 seconds); the player also gives light */
void func_0600a86c(void)
{
    if (D_0605bdd8 == 0) {
        D_0605bdd8 = 1;
        add_tint(-16, -16, 64);
        func_06018288(D_06074a2c->info, 15, 15, 15);
        func_0601df28(0, D_060b0a40[1] + 16);
        func_06009d00("You got the Quad Damage");
    }
    D_06074c50 = 900;
    D_06074bc8 = -1;
}
