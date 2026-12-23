#include "FIXED.H"
extern int D_060662d4, D_060662d8;

/* map: zoom in */
void func_06015778(void)
{
    D_060662d4 = FIXED_MUL(D_060662d4, 70000);
    if (D_060662d4 > 20000)
        D_060662d4 = 20000;
}

/* the map now shows everything */
void func_060157a0(void)
{
    D_060662d8 = 1;
}
