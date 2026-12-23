#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
extern void func_0603e98c();

/* n groups of sparks around p */
void func_0603ea50(vec_t *p, int sect, short c, int n)
{
    vec_t v;

    while (n > 0) {
        n--;
        v.x = p->x + ((func_0601312c() & 7) << 16) - ((func_0601312c() & 3) << 16);
        v.y = p->y + ((func_0601312c() & 7) << 16) - ((func_0601312c() & 3) << 16);
        v.z = p->z + ((func_0601312c() & 7) << 16) - ((func_0601312c() & 3) << 16);
        func_0603e98c(&v, sect, c);
    }
}
