#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { char pad[8]; short sect, flags; } wall_t;
extern wall_t *func_0602c330();
static __inline__ int abs(int x) { return x < 0 ? -x : x; }

/* can a see b? walk from sector to sector along the line */
int func_0602c7d8(info_t *a, info_t *b)
{
    vec_t d;
    vec_t p;
    vec_t *dir;
    int t;
    int n;
    int s;
    int goal;
    wall_t *w;
    p = a->pos;
    p.y += a->radius;
    d.x = b->pos.x - p.x;
    d.y = b->pos.y - p.y;
    d.z = b->pos.z - p.z;
    while (((abs(d.x) > 0x80000) || (abs(d.y) > 0x80000)) || (abs(d.z) > 0x80000)) {
        d.x >>= 1;
        d.y >>= 1;
        d.z >>= 1;
    }
    s = a->sect;
    goal = b->sect;
    dir = &d;
    n = 0;
    for (;;) {
        if ((n++) > 50) {
            return 0;
        }
        do {
            if (s == goal) {
                return 1;
            }
        } while (0);
        w = func_0602c330(dir, &p, s, &t);
        if (w->sect == (-1)) {
            return 0;
        }
        if (w->flags & 8) {
            return 0;
        }
        s = w->sect;
    }
}
