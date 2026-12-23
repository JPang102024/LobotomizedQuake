#include "ENT.H"
#include "FIXED.H"
typedef struct { unsigned short v[4]; short sect, flags, pad[7], nx, ny, nz; int d; int pad2; } wall_t;   /* 40 bytes */
typedef struct { short x, y, z, light; } vert_t;
typedef struct { int x, y; } pt_t;
extern vert_t *D_060745a0;
extern int abs(int);

/* how far outside wall w is the point reached at time t? */
int func_0602c0d4(int t, int *dir, int *pos, wall_t *w)
{
    int p[3];
    vec_t q;
    pt_t v[4];
    int i, d, y;

    for (i = 0; i < 3; i++)
        p[i] = FIXED_MUL(dir[i], t) + pos[i];
    switch (abs(w->nx) < abs(w->nz) ? 2 : 0) {
    case 0:
        for (i = 0; i < 4; i++) {
            v[i].x = D_060745a0[w->v[i]].z << 16;
            v[i].y = D_060745a0[w->v[i]].y << 16;
        }
        q.x = p[2];
        q.y = p[1];
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            v[i].x = D_060745a0[w->v[i]].x << 16;
            v[i].y = D_060745a0[w->v[i]].y << 16;
        }
        q.x = p[0];
        q.y = p[1];
        break;
    }
    if (abs(v[1].x - v[0].x) <= 0xffff)
        return 0x3e800000;
    d = 0;
    if (abs(v[1].x - v[0].x) <= 0xffff)
        return 0x3e800000;
    if (v[0].x <= v[1].x) {
        if (q.x < v[0].x)
            d += abs(q.x - v[0].x);
        if (q.x > v[1].x)
            d += abs(q.x - v[1].x);
    } else {
        if (q.x > v[0].x)
            d += abs(q.x - v[0].x);
        if (q.x < v[1].x)
            d += abs(q.x - v[1].x);
    }
    y = v[0].y + FIXED_MUL(v[1].y - v[0].y, func_0604c5c4(q.x - v[0].x, v[1].x - v[0].x));
    if (q.y > y)
        d += abs(q.y - y);
    y = v[3].y + FIXED_MUL(v[2].y - v[3].y, func_0604c5c4(q.x - v[0].x, v[1].x - v[0].x));
    if (q.y < y)
        d += abs(q.y - y);
    return d;
}
