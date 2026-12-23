#include "ENT.H"
#include "PAD.H"
extern unsigned short func_0601312c();
extern void func_0603e5f4(vec_t *, int, vec_t *, int, char, char, char, char, char, char);

/* 2 particles that float up or down: the trail of a homing missile */
void func_0603eaf0(vec_t *p, int sect)
{
    vec_t v;
    int i, c;

    for (i = 0; i < 2; i++) {
        v.x = 0;
        v.y = (short)func_0601312c() * 2;
        v.z = 0;
        c = func_0601312c() & 127;
        func_0603e5f4(p, sect, &v, (func_0601312c() & 7) + 15, c - 128, c, c - 128, -128, 0, -128);
    }
}
