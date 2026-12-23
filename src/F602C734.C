#include "FIXED.H"
typedef struct { char pad[8]; short sect, flags; } edge_t;

/* from org in direction dir to the wall of the sector: 2 = an opening (osect = behind it), 1 = solid */
int func_0602c734(int *dir, int *org, int sect, int *out, int *osect)
{
    int t, i;
    edge_t *e = (edge_t *)func_0602c330(dir, org, sect, &t);

    for (i = 0; i < 3; i++)
        out[i] = FIXED_MUL(dir[i], t) + org[i];
    if (e->sect != -1) {
        *osect = e->sect;
        return 2;
    }
    *osect = sect;
    return 1;
}
