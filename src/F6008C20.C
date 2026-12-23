#include "ENT.H"
#include "PAD.H"
extern ent_t *D_060b1540, *D_060c2620, *D_06074a08;
extern void func_0602a684();

/* go on to the next camera */
void func_06008c20(void)
{
    if (D_06074a08) {
        func_0602a684(D_06074a08, D_060c2620);
        D_06074a08 = (ent_t *)D_06074a08->f28;
        func_0602a684(D_06074a08, D_060b1540);
    }
}
