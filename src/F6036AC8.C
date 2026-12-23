#include "ENT.H"
#include "PAD.H"
extern ent_t *D_060b1540, *D_060c2620;
extern void func_0602a7d4();

/* tell everyone that e is dead (message 25) */
void func_06036ac8(ent_t *e)
{
    func_0602a7d4(D_060b1540, 25, e, 0);
    func_0602a7d4(D_060c2620, 25, e, 0);
}
