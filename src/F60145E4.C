#include "ENT.H"
#include "PAD.H"
extern void func_0601df64(), func_0601dd70();

/* the splash sound; large things are louder */
void func_060145e4(info_t *i, int snd)
{
    int n, v, r;

    if (i->radius > 0x10000) {
        func_0601df64(i, &n, &v);
        r = i->radius >> 16;
        if (r <= 47)
            n += 60 - r;
        if (n <= 255)
            func_0601dd70(0, snd, n, v);
    }
}
