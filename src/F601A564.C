#include "ENT.H"
typedef struct { short v[4], next, flags; short pad[14]; } wall_t;              /* 40 bytes */
typedef struct { short x0, x1, y0, y1; int z; short s12, flags; int pad[11]; } view_t;    /* 60 bytes */
typedef struct { short x0, y0, x1, y1; int z; } box_t;                          /* 12 bytes */
extern sector_t *D_060745b8;
extern wall_t *D_0607459c;
extern view_t D_060a1f90[], *D_060a0190[];
extern box_t D_06085780[];
extern int D_060a1788;
extern void func_0601a0bc();

/* pass the visible window of sector n on to the sectors behind its openings */
void func_0601a564(int n)
{
    sector_t *s = &D_060745b8[n];
    view_t *v = &D_060a1f90[n], *q;
    int i, x0, y0, x1, y1, grew;

    if (!(v->flags & 4))
        func_0601a0bc(n);
    for (i = s->first; i <= s->last; i++) {
        if (D_0607459c[i].next == -1)
            break;
        x0 = D_06085780[i].x0;
        if (x0 == -32000)
            continue;
        x1 = D_06085780[i].x1;
        y0 = D_06085780[i].y0;
        y1 = D_06085780[i].y1;
        q = &D_060a1f90[D_0607459c[i].next];
        if (x0 < v->x0)
            x0 = v->x0;
        if (y0 < v->y0)
            y0 = v->y0;
        if (x1 > v->x1)
            x1 = v->x1;
        if (y1 > v->y1)
            y1 = v->y1;
        if (x1 <= x0 || y1 <= y0)
            continue;
        if (!(q->flags & 2)) {
            q->x0 = x0;
            q->y0 = y0;
            q->x1 = x1;
            q->y1 = y1;
            q->flags |= 3;
            q->z = D_06085780[i].z;
            D_060a0190[D_060a1788++] = q;
        } else {
            if (D_06085780[i].z < q->z)
                q->z = D_06085780[i].z;
            grew = 0;
            if (x0 < q->x0) {
                q->x0 = x0;
                grew = 1;
            }
            if (y0 < q->y0) {
                q->y0 = y0;
                grew = 1;
            }
            if (x1 > q->x1) {
                q->x1 = x1;
                grew = 1;
            }
            if (y1 > q->y1) {
                q->y1 = y1;
                grew = 1;
            }
            if (grew)
                q->flags |= 1;
        }
    }
}
