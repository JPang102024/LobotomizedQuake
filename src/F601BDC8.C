#include "ENT.H"
typedef struct { int m[12]; } mat_t;
typedef struct { short x, y; } pos_t;
typedef struct { short clip[4]; char pad[52]; } vis_t;     /* 60 bytes */
extern short *D_060b0a0c;
extern v8_t *D_060b0a30, *D_060b0a1c;
extern vis_t D_060a1f90[];
extern info_t *D_06074b74;
extern int func_0604b75c(), func_0604b710();
extern void func_0604c4e4(), func_0603caa8();
extern void func_060350a8(short, short, short, short, pos_t *, short *);

/* draw a flat sprite that stands in the world: upright, or lying on the floor */
void func_0601bdc8(info_t *i, mat_t *view)
{
    vec_t ax, ay, c;
    pos_t p[4];
    vec_t o;
    mat_t m;
    vec_t t, v;
    int k, j, size, type, x, y;

    o.x = i->pos.x;
    o.y = i->pos.y - i->radius;
    o.z = i->pos.z;
    func_0604c4e4(view, &o, &c);
    m = *view;
    m.m[3] = 0;
    m.m[7] = 0;
    m.m[11] = 0;
    t.x = func_0604b75c(i->f32);
    t.y = 0;
    t.z = func_0604b710(i->f32);
    func_0604c4e4(&m, &t, &ax);
    if (i->flags & 0x100000) {
        t.x = 0;
        t.y = -0x10000;
        t.z = 0;
    } else {
        t.x = func_0604b710(i->f32);
        t.y = 0;
        t.z = -func_0604b75c(i->f32);
    }
    func_0604c4e4(&m, &t, &ay);
    k = i->f40 + D_060b0a0c[i->s70];
    for (j = D_060b0a30[k].a; j < D_060b0a30[k + 1].a; j++) {
        type = func_06016854(D_060b0a1c[j].c);
        size = 64;
        if (type == 3 || type == 4)
            size = 32;
        x = D_060b0a1c[j].a;
        y = D_060b0a1c[j].b;
        v.x = c.x + x * ax.x + y * ay.x;
        v.y = c.y + x * ax.y + y * ay.y;
        v.z = c.z + x * ax.z + y * ay.z;
        if (v.z <= 0x1fffff)
            continue;
        func_0603caa8(&v, &p[0]);
        v.x += size * ax.x;
        v.y += size * ax.y;
        v.z += size * ax.z;
        if (v.z <= 0x1fffff)
            continue;
        func_0603caa8(&v, &p[1]);
        v.x += size * ay.x;
        v.y += size * ay.y;
        v.z += size * ay.z;
        if (v.z <= 0x1fffff)
            continue;
        func_0603caa8(&v, &p[2]);
        v.x -= size * ax.x;
        v.y -= size * ax.y;
        v.z -= size * ax.z;
        if (v.z <= 0x1fffff)
            continue;
        func_0603caa8(&v, &p[3]);
        if (func_060177e4(p, D_060a1f90[D_06074b74->sect].clip))
            func_060350a8(0, 0x14a0, 0, func_06016c40(D_060b0a1c[j].c), p, 0);
    }
}
