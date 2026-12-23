#include "FIXED.H"
typedef struct { char pad[8]; short sect, flags; } edge_t;

/* walk from sector to sector along dir until something solid; the hit point goes to out */
edge_t *func_0602c650(int *dir, int *org, int sect, int *out)
{
    int t, d, j, i = 0;
    edge_t *e;

    for (;;) {
        if (i++ > 50)
            return 0;
        e = (edge_t *)func_0602c330(dir, org, sect, &t);
        d = t;
        if (e->sect == -1)
            break;
        if (e->flags & 8)
            break;
        sect = e->sect;
    }
    for (j = 0; j < 3; j++)
        do {
            int *p = &org[j];

            out[j] = FIXED_MUL(dir[j], d) + *p;
        } while (0);
    return e;
}
