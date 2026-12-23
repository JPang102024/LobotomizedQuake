#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern char D_06064e34[][6];
extern void func_0603e5f4(vec_t *, int, vec_t *, int, char, char, char, char, char, char);

/* three sparks with colour set c */
void func_0603e98c(vec_t *p, int sect, short c)
{
    vec_t v;
    int i;

    for (i = 0; i < 3; i++) {
        v.x = func_0601312c() - 0x8000;
        v.y = ((func_0601312c() & 3) << 16) - 0x2ffff;
        v.z = func_0601312c() - 0x8000;
        func_0603e5f4(p, sect, &v, (func_0601312c() & 3) + 6, D_06064e34[c][0], D_06064e34[c][1],
                      D_06064e34[c][2], D_06064e34[c][3], D_06064e34[c][4], D_06064e34[c][5]);
    }
}
