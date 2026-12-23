#include "ENT.H"
extern info_t *D_0607e120[];
extern short D_06063d66;
extern char D_0605bc38;
extern void func_0602a7c4(), func_060355c0(), func_0601b69c(), func_0601bdc8(), func_0601c214(), func_0601b840();

static __inline__ int dist(info_t *o, vec_t *p)
{
    return (abs(o->pos.x - p->x) >> 16) + (abs(o->pos.y - p->y) >> 16) + (abs(o->pos.z - p->z) >> 16);
}

static __inline__ void swap(info_t **a, info_t **b)
{
    info_t *t = *a;

    *a = *b;
    *b = t;
}

/* draw the things in a sector, farthest first */
void func_0601c9f8(vec_t *pos, int m, int sect)
{
    info_t *list[100], *o;
    short clip[8];
    int i, j, k, n;

    n = 0;
    o = D_0607e120[sect];
    while (n < 100) {
        if (!o)
            break;
        if (o->s70 != -1 && !(o->flags & 128))
            list[n++] = o;
        else if (o->f56)
            func_0602a7c4(o->f56, 5, 0, 0);
        o = o->next;
    }
    if (!n)
        return;
    for (i = 1; i < n; i++)
        for (j = i; j > 0; j--) {
            if (dist(list[j - 1], pos) >= dist(list[j], pos))
                break;
            swap(&list[j], &list[j - 1]);
        }
    clip[0] = 0;
    clip[1] = 10;
    clip[2] = 320;
    clip[3] = D_06063d66 + 120;
    func_060355c0(clip);
    for (k = 0; k < n; k++) {
        o = list[k];
        if (o->flags & 0x20000)
            func_0601b69c(o, m);
        else if (o->flags & 0x300000)
            func_0601bdc8(o, m);
        else {
            if (o->f56)
                func_0602a7c4(o->f56, 5, 0, 0);
            if (o->flags & 0x2000000) {
                if (D_0605bc38)
                    func_0601c214(o, m);
            } else
                func_0601b840(o, m, pos, sect);
        }
    }
}
