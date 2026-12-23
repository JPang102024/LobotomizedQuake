#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
extern short *D_060b0a0c;
extern v8_t *D_060b0a30;
extern void func_0601e044();

/* advance the sprite's animation; returns the frame's flags (0x4000 = wrapped) */
int func_06014e10(info_t *i)
{
    int k, v;

    if (i->s70 < 0)
        return 0;
    k = D_060b0a0c[i->s70] + i->f40;
    if (D_060b0a30[k].c != -1)
        func_0601e044(i, i, D_060b0a30[k].c);
    v = D_060b0a30[k].b;
    i->f40++;
    if (k + 1 >= D_060b0a0c[i->s70 + 1]) {
        i->f40 = 0;
        v |= 0x4000;
    }
    return v;
}
