#include "TINT.H"
extern int D_0605bdcc, D_0605bdd0, D_0605bdd4;
extern int D_06074a24, D_06074b40, D_06074c60, D_06074b6c, D_06074b70, D_06074cac;
extern void func_0600a918();

/* cancel every power-up */
void func_0600abc8(void)
{
    if (D_0605bdcc) {
        D_0605bdcc = 0;
        add_tint(-48, -48, -48);
    }
    D_06074a24 = 0;
    D_06074b40 = -1;
    if (D_0605bdd0) {
        D_0605bdd0 = 0;
        add_tint(-64, 16, 16);
    }
    D_06074c60 = 0;
    D_06074b6c = -1;
    if (D_0605bdd4) {
        D_0605bdd4 = 0;
        add_tint(16, -64, 16);
    }
    D_06074b70 = 0;
    D_06074cac = -1;
    func_0600a918();
}
