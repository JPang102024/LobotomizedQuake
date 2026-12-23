#include "ENT.H"
#include "PAD.H"
extern void func_0603e5f4(vec_t *, int, vec_t *, int, char, char, char, char, char, char);

/* 2 particles that drip down: blood */
void func_0603e924(vec_t *p, int sect)
{
    vec_t v;
    int i;

    for (i = 0; i < 2; i++) {
        v.x = 0;
        v.y = -0x20000;
        v.z = 0;
        func_0603e5f4(p, sect, &v, (func_0601312c() & 7) + 30, -64, 0, 0, 0, 0, 0);
    }
}
