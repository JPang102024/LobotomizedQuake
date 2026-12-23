#include "ENT.H"
typedef struct { short x, y; } xy_t;
typedef struct { short r[6]; xy_t p[5]; } cmd_t;
typedef struct part { char c0, c1; unsigned char r, g, b, pad[3]; vec_t pos; int f20, f24, f28; struct part *next; } part_t;
extern part_t *D_0607347c[];
extern void func_060357b8();

/* draw sector n's particles as small squares */
void func_0603e33c(int n, int *mtx)
{
    part_t *p;
    cmd_t *c;
    int d, s, x, y;

    for (p = D_0607347c[n]; p; p = p->next) {
        c = (cmd_t *)func_06035728();
        d = func_0603cd68(mtx, &p->pos, 0x200000, &c->p[0]) >> 16;
        if (d <= 31 || c->p[0].y > 100) {
            func_060357b8();
            continue;
        }
        if (d <= 63)
            s = 3;
        else if (d <= 129)
            s = 2;
        else if (d <= 219)
            s = 1;
        else
            s = 0;
{ xy_t *a = &c->p[1];
x = c->p[0].x;
y = c->p[0].y;
a->x = x + s; a->y = y;
 a = &c->p[2];
a->x = x + s; a->y = y + s;
a = &c->p[3];
a->x = x; a->y = y + s;
}
        c->r[0] = 4;
        c->r[2] = 232;
        c->r[3] = 0x8000 | ((p->b >> 3) << 10) | ((p->g >> 3) << 5) | (p->r >> 3);
    }
}
