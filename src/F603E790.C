#include "ENT.H"
#include "PAD.H"
extern unsigned short func_0601312c();
extern void func_0603e5f4(vec_t *, int, vec_t *, int, char, char, char, char, char, char);

/* 60 fast particles, from yellow to red: an explosion */
void func_0603e790(vec_t *p, int sect)
{
    vec_t v;
    int i;
    int c;

    for (i = 0; i < 60; i++) {
        v.x = (short)func_0601312c() * 16;
        v.y = (short)func_0601312c() * 16;
        v.z = (short)func_0601312c() * 16;
        c = func_0601312c() & 127;
        func_0603e5f4(p, sect, &v, (func_0601312c() & 7) + 20, c - 128, c - 128, c, 64, 0, 0);
    }
}
