#include "ENT.H"
#include "MKENT.H"
typedef struct { unsigned short v[4]; short sect, flags, pad[7], nx, ny, nz; int d; int pad2; } wall_t;   /* 40 bytes */
extern sector_t *D_060745b8;
extern wall_t *D_0607459c;

/* is point p inside sector n? */
static __inline__ int inside(vec_t *p, int n)
{
    sector_t *s = &D_060745b8[n];
    vec_t v;
    wall_t *e;
    int j, d;

    for (j = s->first; j <= s->last; j++) {
        e = &D_0607459c[j];
        func_060125ec(e->v[0], &v);
        d = ((p->x - v.x) >> 16) * (e->nx << 2) + ((p->y - v.y) >> 16) * (e->ny << 2) + ((p->z - v.z) >> 16) * (e->nz << 2);
        if (d < -0x4000)
            return 0;
    }
    return 1;
}

/* the sector that holds point p, looking outwards from sector sect */
int func_060154cc(vec_t *p, int sect)
{
    short q[1000];
    int n, head, j, k;
    sector_t *s;

    q[0] = sect;
    n = 1;
    for (head = 0; head < n; head++) {
        if (inside(p, q[head]))
            return q[head];
        if (head > 10)
            return sect;
        s = &D_060745b8[q[head]];
        for (j = s->first; j <= s->last; j++) {
            if (D_0607459c[j].sect == -1)
                continue;
            for (k = 0; k < n; k++)
                if (q[k] == D_0607459c[j].sect)
                    break;
            if (k >= n) {
                q[n] = D_0607459c[j].sect;
                n++;
            }
        }
    }
    return sect;
}
