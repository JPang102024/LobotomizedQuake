#include "FIXED.H"
typedef struct body { int pad[11]; struct body *next; int pad2[9]; } body_t;    /* 84 bytes */
typedef struct { short v[4], next, flags; short pad[14]; } wall_t;              /* 40 bytes */
extern body_t *D_0607e120[], D_06074cc0[];
extern wall_t *D_0607459c;
extern int func_0602bfac();
extern wall_t *func_0602c330();

/* nearest body in the sector that the ray hits */
static __inline__ body_t *nearest(body_t *self, int *dir, int *pos, int sect, int *dist)
{
    body_t *b, *hit = 0;
    int best = 0x75300000, t;

    for (b = D_0607e120[sect]; b; b = b->next)
        if (b != self && func_0602bfac(dir, pos, b, &t) && t < best) {
            best = t;
            hit = b;
        }
    if (hit)
        *dist = best;
    return hit;
}

/* trace a ray through the sectors; returns what it hit: 0x80000 | body or 0x40000 | wall */
int func_0602c500(body_t *self, int *dir, int *pos, int sect, int *out, int *osect)
{
    int t, i, n = 0;
    body_t *b;
    wall_t *w;

    while (1) {
        if (n++ > 50)
            return 0;
        b = nearest(self, dir, pos, sect, &t);
        if (b) {
            *osect = sect;
            for (i = 0; i < 3; i++)
                out[i] = FIXED_MUL(dir[i], t) + pos[i];
            return (b - D_06074cc0) | 0x80000;
        }
        w = func_0602c330(dir, pos, sect, &t);
        if (w->next != -1 && !(w->flags & 8)) {
            sect = w->next;
            continue;
        }
        *osect = sect;
        for (i = 0; i < 3; i++)
            out[i] = FIXED_MUL(dir[i], t) + pos[i];
        return (w - D_0607459c) | 0x40000;
    }
}
