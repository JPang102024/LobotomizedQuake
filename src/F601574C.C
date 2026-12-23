#include "FIXED.H"
extern int D_060662d4;

/* map: zoom out */
void func_0601574c(void)
{
    D_060662d4 = FIXED_MUL(D_060662d4, 60000);
    if (D_060662d4 <= 1999)
        D_060662d4 = 2000;
}
