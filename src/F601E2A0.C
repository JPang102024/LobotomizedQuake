#include "ENT.H"
#include "PAD.H"
extern short D_060b1270[];
extern char D_06063dd0[];
extern void func_0603e818(), func_0601e044();

/* a flash, sparks and a bang, for something that appears */
void func_0601e2a0(vec_t *p, int sect)
{
    func_0603e818(p, sect);
    func_0601e784(sect, p->x, p->y, p->z, D_06063dd0, 0x3000);
    func_0601e044(0, p, D_060b1270[164]);
}
