#include "ENT.H"
#include "PAD.H"
extern unsigned short func_0601312c();
extern void func_0603e5f4(vec_t *, int, vec_t *, int, char, char, char, char, char, char);

/* 80 slow particles of one colour each: something appears or disappears */
void func_0603e818(vec_t *p, int sect)
{
    vec_t v;
    int i, c;

    for (i = 0; i < 80; i++) {
        v.x = (short)func_0601312c() * 8;
        v.y = (short)func_0601312c() * 8;
        v.z = (short)func_0601312c() * 8;
        c = func_0601312c() & 597;
        func_0603e5f4(p, sect, &v, (func_0601312c() & 7) + 10, c, c, c, c, c, c);
    }
}
