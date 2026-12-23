#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { short v[4], sect, flags, pad[14]; } wall_t;
extern wall_t *D_0607459c;
extern sector_t *D_060745b8;

/* add the neighbours of sector n that i overlaps to list */
void func_06013c94(int n, info_t *i, short *list, int *count)
{
    sector_t *s = &D_060745b8[n];
    wall_t *w;
    int j, k;

    for (j = s->first; j <= s->last; j++) {
        w = &D_0607459c[j];
        if (w->sect == -1)
            break;
        if (w->flags & i->flags & 0x1f00)
            continue;
        if (func_060135c0(w, i, n)) {
            for (k = 0; k < *count; k++)
                if (list[k] == D_0607459c[j].sect)
                    break;
            if (k >= *count)
                list[(*count)++] = D_0607459c[j].sect;
        }
    }
}
