#include "ENT.H"
extern ent_t *D_060b1540;
extern int D_0606494c;
extern void func_0602a7d4();

/* give everything that is awake one step of time (message 0) */
void func_06037530(void)
{
    func_0602a7d4(D_060b1540, 0, 0, 0);
    D_0606494c++;
}
