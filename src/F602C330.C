#include "ENT.H"
typedef struct { unsigned short v[4]; short sect, flags, pad[7], nx, ny, nz; int d; int pad2; } wall_t;   /* 40 bytes */
extern sector_t *D_060745b8;
extern wall_t *D_0607459c;
extern int abs(int);

/* when does a point moving along dir from pos reach the plane of wall p? */
static __inline__ int when(int a, int b, wall_t *p)
{
    int d = func_060177b8(a, &p->nx);
    int e, t;

    if (d > -100)
        return 0x7fffffff;
    t = p->d + func_060177b8(b, &p->nx);
    e = t >> 14;
    if (abs(e) > abs(d))
        return 0x7fffffff;
    return -func_0604c5c4(t, d);
}

/* first wall of the sector hit when moving along dir from pos; its time goes to *out */
wall_t *func_0602c330(int dir, int pos, int sect, int *out)
{
    int t[128];
    int i, n, best, min, lim, pick;
    sector_t *s = &D_060745b8[sect];

    min = 0x7ffcffff;
    best = -1;
    for (i = s->first, n = 0; i <= s->last; i++, n++) {
        t[n] = when(dir, pos, &D_0607459c[i]);
        if (t[n] < min) {
            min = t[n];
            best = i;
        }
    }
    if (best == -1)
        return 0;
    pick = best;
    lim = 0x20000;
    for (i = s->first, n = 0; i <= s->last; i++, n++) {
        if (D_0607459c[i].ny == 0 && t[n] < min + 0x30000) {
            int v = func_0602c0d4(t[n], dir, pos, &D_0607459c[i]);

            if (v < lim) {
                lim = v;
                pick = i;
            }
        }
    }
    *out = t[pick - s->first];
    return &D_0607459c[pick];
}
