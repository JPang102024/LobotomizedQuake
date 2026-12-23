#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { unsigned short v[4]; short sect, flags, pad[8], tex, pad2[5]; } wall_t;
typedef struct node { struct node *next; int f4; } node_t;
extern node_t *D_060c3120, D_060c2e00[100];
extern sector_t *D_060745b8;
extern wall_t *D_0607459c;
extern int D_06074578;
extern vec_t *func_060125ec();

/* free list for sorting; and mark the openings that are a step of more than 16 units up */
void func_0602c8b0(void)
{
    vec_t v;
    int i, j, n;

    D_060c3120 = 0;
    for (i = 0; i < 100; i++) {
        D_060c2e00[i].next = D_060c3120;
        D_060c3120 = &D_060c2e00[i];
    }
    for (n = 0; n < D_06074578; n++)
        for (j = D_060745b8[n].first; j <= D_060745b8[n].last; j++) {
            if (D_0607459c[j].tex)
                continue;
            if (D_0607459c[j].sect == -1)
                break;
            if (func_0601261c(n, func_060125ec(D_0607459c[j].v[3], &v)) > 0x100000)
                D_0607459c[j].flags |= 16;
        }
}
