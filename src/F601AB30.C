#include "ENT.H"
typedef struct { unsigned short v[4]; short sect, flags, pad[7], nx, ny, nz; int d; int *obj; } wall_t;   /* 40 bytes */
typedef struct { short x0, x1, y0, y1; int z; short s12, flags; int pad[11]; } view_t;    /* 60 bytes */
typedef struct { short a[6], first, last, flags; char pad[6]; signed char num, group; char pad2[2]; } sect_t;     /* 28 bytes */
extern sect_t *D_060745b8;
extern wall_t *D_0607459c;
extern view_t D_060a1f90[];
extern unsigned char (*D_06074584)[128];
extern info_t *D_06074b74;
extern int func_0604c604();

/* which side of wall w is d on? */
static __inline__ int side(wall_t *w, vec_t *d)
{
    vec_t n;

    n.x = w->nx << 2;
    n.y = w->ny << 2;
    n.z = w->nz << 2;
    return func_0604c604(d, &n);
}

/* sort the visible sectors by depth, then put right the ones that a shared wall decides */
void func_0601ab30(view_t **a, int n, int fix)
{
    int i, j, k, m;
    view_t *t;
    sect_t *s, *q;
    wall_t *w;
    vec_t v, d;

    for (i = 1; i < n; i++) {
        t = a[i];
        for (j = i; j > 0; j--) {
            if (a[j - 1]->z >= t->z)
                break;
            a[j] = a[j - 1];
        }
        if (j != i)
            a[j] = t;
    }
    if (!fix)
        return;
    for (i = 0; i < n; i++) {
        s = &D_060745b8[a[i] - D_060a1f90];
        if (!(s->flags & 2))
            continue;
        for (j = n - 1; j > i; j--) {
            q = &D_060745b8[a[j] - D_060a1f90];
            if (!(q->flags & 2))
                continue;
            if (s->group != q->group)
                continue;
            k = D_06074584[s->num][q->num];
            if (k & 128)
                w = &D_0607459c[q->first + (k & 127)];
            else
                w = &D_0607459c[s->first + (k & 127)];
            func_060125ec(w->v[0], &v);
            d.x = D_06074b74->pos.x - v.x;
            d.y = D_06074b74->pos.y - v.y;
            d.z = D_06074b74->pos.z - v.z;
            if (((k & 128) && side(w, &d) < 0) || (!(k & 128) && side(w, &d) > 0)) {
                t = a[i];
                for (m = i; m < j; m++)
                    a[m] = a[m + 1];
                a[m] = t;
                break;
            }
        }
    }
}
