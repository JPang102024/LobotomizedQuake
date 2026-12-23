#include "ENT.H"
#include "PAD.H"
extern short *D_060b0a0c;

/* pick a random entry of this sprite's sequence */
void func_06014ea4(info_t *i)
{
    int k = i->s70;
    int n = D_060b0a0c[k + 1] - D_060b0a0c[k];

    if (n == 1)
        i->f40 = 0;
    else
        i->f40 = (unsigned short)func_0601312c() % n;
}
