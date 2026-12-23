#include "ENT.H"
typedef struct { unsigned short v[4]; short pad[16]; } wall_t;
extern sector_t *D_060745b8;
extern wall_t *D_0607459c;
extern v8_t *D_060745a0;
extern unsigned short func_0601312c();
extern void func_0603e5f4(vec_t *, int, vec_t *, int, char, char, char, char, char, char);

/* a column of six sparks below the top of wall n */
void func_0603ed88(int sect, int n)
{
    vec_t dir, p;

    dir.x = 0x140000;
    dir.y = 0xffdd0000;
    dir.z = 0x40000;
    p.x = D_060745b8[sect].x;
    p.x = ((p.x + D_060745a0[D_0607459c[n].v[func_0601312c() & 3]].a) >> 1) << 16;
    p.y = D_060745a0[D_0607459c[n].v[0]].b;
    if (D_060745a0[D_0607459c[n].v[1]].b < p.y)
        p.y = D_060745a0[D_0607459c[n].v[1]].b;
    if (D_060745a0[D_0607459c[n].v[2]].b < p.y)
        p.y = D_060745a0[D_0607459c[n].v[2]].b;
    if (D_060745a0[D_0607459c[n].v[3]].b < p.y)
        p.y = D_060745a0[D_0607459c[n].v[3]].b;
    p.y = (p.y << 16) - 0x200000;
    p.z = D_060745b8[sect].z;
    p.z = ((p.z + D_060745a0[D_0607459c[n].v[func_0601312c() & 3]].c) >> 1) << 16;
    func_0603e5f4(&p, sect, &dir, (func_0601312c() & 7) + 50, 140, 140, 140, 140, 140, 140);
    p.y += 0x60000;
    func_0603e5f4(&p, sect, &dir, (func_0601312c() & 7) + 50, 110, 110, 110, 110, 110, 110);
    p.y += 0x60000;
    func_0603e5f4(&p, sect, &dir, (func_0601312c() & 7) + 50, 80, 80, 80, 80, 80, 80);
    p.y += 0x60000;
    func_0603e5f4(&p, sect, &dir, (func_0601312c() & 7) + 50, 50, 50, 50, 50, 50, 50);
    p.y += 0x60000;
    func_0603e5f4(&p, sect, &dir, (func_0601312c() & 7) + 50, 30, 30, 30, 30, 30, 30);
    p.y += 0x60000;
    func_0603e5f4(&p, sect, &dir, (func_0601312c() & 7) + 50, 30, 30, 30, 30, 30, 30);
}
