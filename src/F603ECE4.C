#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
extern void func_0603e5f4(vec_t *, int, vec_t *, int, char, char, char, char, char, char);

/* the same, slower and in another colour */
void func_0603ece4(vec_t *p, vec_t *dir, int sect)
{
    vec_t v;
    int i, c, t;

    for (i = 0; i < 6; i++) {
        t = dir->z;
        v.x = (!(i & 1) ? -t : t) >> 3;
        v.y = 0;
        t = dir->x;
        v.z = ((i & 1) ? -t : t) >> 3;
        c = func_0601312c() & 127;
        func_0603e5f4(p, sect, &v, (func_0601312c() & 7) + 10, c - 128, c, c, c - 128, 0, 0);
    }
}
