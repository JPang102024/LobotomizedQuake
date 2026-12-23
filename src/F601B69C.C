#include "ENT.H"
extern int D_06063d60;
extern int func_0601b584(), func_0604c5c4();
extern void func_0604c4e4(), func_0603caa8();
extern void func_060357c8(int, short, short *, int), func_06035af8(int, short, short *, int);
#define RGB(r, g, b) (0x8000 | ((b) << 10) | ((g) << 5) | (r))

/* draw a beam from the thing's position to its end point: a flickering line, or a flat strip */
void func_0601b69c(info_t *i, int m)
{
    int a[3], b[3];
    vec_t v;
    short p[8];
    int w;

    func_0604c4e4(m, i, a);
    v.x = i->f32;
    v.y = i->f36;
    v.z = i->f40;
    func_0604c4e4(m, &v, b);
    if (i->flags & 0x40000) {
        if (func_0601b584(a, b, 0, 2, 1, 1))
            return;
        if (func_0601b584(a, b, 0, 2, 1, 0))
            return;
        if (func_0601b584(a, b, 1, 2, 0, 0))
            return;
        if (func_0601b584(a, b, 1, 2, 0, 1))
            return;
        func_0603caa8(a, &p[0]);
        func_0603caa8(b, &p[2]);
        func_06035af8(0x4eb, RGB(abs(D_06063d60 - 31), 15, 31 - abs(D_06063d60 - 31)), p, 0);
    } else {
        if (a[2] <= 0x1fffff && b[2] <= 0x1fffff)
            return;
        if (a[2] <= 0x1fffff)
            a[2] = 0x200000;
        if (b[2] <= 0x1fffff)
            b[2] = 0x200000;
        func_0603caa8(a, &p[0]);
        func_0603caa8(b, &p[2]);
        w = func_0604c5c4(0x1e00000, b[2]) >> 16;
        p[4] = p[2] - w;
        p[5] = p[3];
        p[6] = p[0] - w;
        p[7] = p[1];
        func_060357c8(0x4e8, i->s74, p, 0);
    }
}
