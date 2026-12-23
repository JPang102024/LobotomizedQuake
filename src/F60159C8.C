#include "ENT.H"
#include "FIXED.H"
typedef struct { short x, y; } pos_t;
typedef struct { unsigned short v[4]; short pad[16]; } wall_t;   /* 40 bytes */
typedef struct { short a, b, x, y, z, h, first, last, flags, pad2[5]; } sect_t;   /* 28 bytes */
extern sect_t *D_060745b8;
extern wall_t *D_0607459c;
extern int D_060662d4, D_060662d8, D_06074578;
extern char D_0607f0d0[], D_06074cb0;
extern short D_06063c02;
extern info_t *D_06074b74;
extern int func_0604b75c(), func_0604b710();
extern void func_060355c0(), func_060121a4();
extern void func_06035af8(int, short, pos_t *, int);
#define RGB(r, g, b) (0x8000 | ((b) << 10) | ((g) << 5) | (r))

/* automap */
void func_060159e0(int px, int pz, int unused, int ang, int sect)
{
    pos_t p[2];
    vec_t a, b;
    vec_t q, r, v;
    char buf[160];
    int i, dim, h, j, col;

    a.x = FIXED_MUL(func_0604b75c(ang), D_060662d4);
    a.y = FIXED_MUL(func_0604b710(ang), D_060662d4);
    b.x = a.y;
    b.y = -a.x;
    p[0].x = 0;
    p[0].y = 10;
    p[1].x = 320;
    p[1].y = 210;
    func_060355c0(p);
    h = D_060745b8[sect].h;
    for (i = 0; i < D_06074578; i++) {
        dim = 0;
        if (D_060745b8[i].flags & 32)
            continue;
        if (!(D_060745b8[i].flags & 4)) {
            if (!D_060662d8)
                continue;
            col = 0xbdef;
        } else {
            col = (D_060745b8[i].h - h) >> 4;
            if (col < 0) {
                int k;

                if (col < -31) {
                    col = -31;
                    dim = 1;
                }
                k = col + 31;
                col = RGB(31, k, k);
            } else if (col > 0) {
                int k;

                if (col > 31) {
                    col = 31;
                    dim = 1;
                }
                k = 31 - col;
                col = RGB(k, k, 31);
            } else
                col = 0xffff;
        }
        for (j = D_060745b8[i].first; j <= D_060745b8[i].last; j++) {
            if (!D_0607f0d0[j])
                continue;
            func_060125ec(D_0607459c[j].v[0], &v);
            q.x = (v.x - px) >> 16;
            q.y = (v.z - pz) >> 16;
            func_060125ec(D_0607459c[j].v[1], &v);
            r.x = (v.x - px) >> 16;
            r.y = (v.z - pz) >> 16;
            p[0].x = (q.x * a.x + q.y * a.y) >> 16;
            p[0].y = (q.x * b.x + q.y * b.y) >> 16;
            p[1].x = (r.x * a.x + r.y * a.y) >> 16;
            p[1].y = (r.x * b.x + r.y * b.y) >> 16;
            if (p[0].x < -160 && p[1].x < -160)
                continue;
            if (p[0].x > 160 && p[1].x > 160)
                continue;
            if (p[0].y < -110 && p[1].y < -110)
                continue;
            if (p[0].y > 90 && p[1].y > 90)
                continue;
            if (dim)
                func_06035af8(0x4eb, col, p, 0);
            else
                func_06035af8(0x4e8, col, p, 0);
        }
    }
    p[0].x = 0;
    p[0].y = -5;
    p[1].x = 0;
    p[1].y = 5;
    func_06035af8(232, D_06063c02, p, 0);
    p[0].x = -5;
    p[0].y = 0;
    p[1].x = 0;
    p[1].y = -5;
    func_06035af8(232, D_06063c02, p, 0);
    p[0].x = 5;
    p[0].y = 0;
    p[1].x = 0;
    p[1].y = -5;
    func_06035af8(232, D_06063c02, p, 0);
    if (D_06074cb0) {
        func_06043fd4(buf, "x:%d y:%d  sector:%d", D_06074b74->pos.x >> 16, D_06074b74->pos.z >> 16, D_06074b74->sect);
        func_060121a4(-90, -100, 1, buf);
    }
}
