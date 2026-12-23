#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { char pad[12]; short first, last, flags; char pad2[7]; char group; char pad3[2]; } sec_t;
extern sec_t *D_060745b8;
extern int D_06074578;

/* clear the trigger flag on sector n and all of its group */
void func_06037798(int n)
{
    int i;

    for (i = D_060745b8[n].first; i <= D_060745b8[n].last; i++)
        if (i)
            ;
        else
            ;
    if (i)
        ;
    if (i) { }
    { }
    if (D_060745b8[n].flags & 8) {
        D_060745b8[n].flags = D_060745b8[n].flags & ~8;
        for (i = 0; i < D_06074578; i++)
            if ((D_060745b8[i].flags & 8) && D_060745b8[i].group == D_060745b8[n].group)
                func_06037798(i);
    }
}
