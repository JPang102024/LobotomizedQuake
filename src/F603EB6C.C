#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern char D_06064e34[][6];
extern void func_0603e5f4(vec_t *, int, vec_t *, int, char, char, char, char, char, char);

/* n sparks with colour set c */
void func_0603eb6c(vec_t *p, int sect, short c, int n)
{
    vec_t v;

    if (n < 0)
        n = -n;
    if (n <= 4)
        n = 5;
    if (n > 25)
        n = 25;
    while (n--) {
        v.x = func_0601312c() - 0x8000;
        v.y = func_0601312c() * 8;
        v.z = func_0601312c() - 0x8000;
        func_0603e5f4(p, sect, &v, (func_0601312c() & 3) + 6, D_06064e34[c][0], D_06064e34[c][1],
                      D_06064e34[c][2], D_06064e34[c][3], D_06064e34[c][4], D_06064e34[c][5]);
    }
}
