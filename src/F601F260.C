#include "ENT.H"
#include "PAD.H"
extern short *D_060b0a20;

/* throw "count" pieces of e, starting with picture "first" */
void func_0601f260(ent_t *e, int first, int count)
{
    int i, k;

    k = D_060b0a20[e->kind] + first;
    for (i = 0; i < count; i++) {
        func_0601f00c(e->info->sect, e->info, k++, e->info->s72 != -1, 0);
    }
}
