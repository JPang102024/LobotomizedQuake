#include "ENT.H"
#include "PAD.H"
typedef struct { unsigned short v[4]; short pad[16]; } wall_t;   /* 40 bytes */
typedef struct { vec_t a; int b; vec_t c; int d; char e0, e1, e2, e3, e4, e5; } q_t;   /* 40 bytes */
extern sector_t *D_060745b8;
extern wall_t *D_0607459c;
extern v8_t *D_060745a0;
extern int D_06064e48;
extern q_t D_060cd440[16];
extern unsigned short func_0601312c();

static __inline__ void spark(vec_t *v1, int b, vec_t *v2, int d, char e0, char e1, char e2, char e3, char e4, char e5)
{
    if (D_06064e48 > 15)
        return;
    D_060cd440[D_06064e48].a = *v1;
    D_060cd440[D_06064e48].b = b;
    D_060cd440[D_06064e48].c = *v2;
    D_060cd440[D_06064e48].d = d;
    D_060cd440[D_06064e48].e0 = e0;
    D_060cd440[D_06064e48].e1 = e1;
    D_060cd440[D_06064e48].e2 = e2;
    D_060cd440[D_06064e48].e3 = e3;
    D_060cd440[D_06064e48].e4 = e4;
    D_060cd440[D_06064e48].e5 = e5;
    D_06064e48++;
}

/* drops that fall from a point on wall w of sector n, darker the higher they are */
void func_0603efc8(int n, int w)
{
    vec_t vel, v;

    vel.x = 0;
    vel.y = -0x230000;
    vel.z = 0;
    v.x = D_060745b8[n].x;
    v.x = (v.x + D_060745a0[D_0607459c[w].v[func_0601312c() & 3]].a) >> 1 << 16;
    v.y = D_060745a0[D_0607459c[w].v[0]].b;
    if (D_060745a0[D_0607459c[w].v[1]].b < v.y)
        v.y = D_060745a0[D_0607459c[w].v[1]].b;
    if (D_060745a0[D_0607459c[w].v[2]].b < v.y)
        v.y = D_060745a0[D_0607459c[w].v[2]].b;
    if (D_060745a0[D_0607459c[w].v[3]].b < v.y)
        v.y = D_060745a0[D_0607459c[w].v[3]].b;
    v.y = (v.y << 16) - 0x200000;
    v.z = D_060745b8[n].z;
    v.z = (v.z + D_060745a0[D_0607459c[w].v[func_0601312c() & 3]].c) >> 1 << 16;
    spark(&v, n, &vel, (func_0601312c() & 7) + 50, 140, 140, 140, 140, 140, 140);
    v.y += 0x60000;
    spark(&v, n, &vel, (func_0601312c() & 7) + 50, 110, 110, 110, 110, 110, 110);
    v.y += 0x60000;
    spark(&v, n, &vel, (func_0601312c() & 7) + 50, 80, 80, 80, 80, 80, 80);
    v.y += 0x60000;
    spark(&v, n, &vel, (func_0601312c() & 7) + 50, 50, 50, 50, 50, 50, 50);
    v.y += 0x60000;
    spark(&v, n, &vel, (func_0601312c() & 7) + 50, 30, 30, 30, 30, 30, 30);
    v.y += 0x60000;
    spark(&v, n, &vel, (func_0601312c() & 7) + 50, 30, 30, 30, 30, 30, 30);
}
