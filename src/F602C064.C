#include "ENT.H"
#include "PAD.H"
extern int abs(int);
typedef struct { char pad[26]; short n[3]; int d; } plane_t;

/* how far from b along direction a until it meets wall p; very far if never */
int func_0602c064(int a, int b, plane_t *p)
{
    int d = func_060177b8(a, p->n);
    int e, t;

    if (d <= -100) {
        t = p->d + func_060177b8(b, p->n);
        e = t >> 14;
        if (abs(e) <= abs(d))
            return -func_0604c5c4(t, d);
    }
    return 0x7fffffff;
}
