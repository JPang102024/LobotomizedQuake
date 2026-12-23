#include "ENT.H"
#include "FIXED.H"
typedef struct { vec_t pos, vel; int pad[8]; ent_t *owner; } body_t;
extern ent_t *D_06074a2c;

static __inline__ void hurt(body_t *b, ent_t *by, int amount, int *dir)
{
    int k;

    b->owner->think(b->owner, 10, amount, by);
    if (dir && b->owner == D_06074a2c && (by == b->owner || ((by->kind & 43) && (ent_t *)by->f28 == b->owner))) {
        k = func_0604c5c4(amount << 16, 0x70000);
        b->vel.x += FIXED_MUL(dir[0], k);
        b->vel.y += FIXED_MUL(dir[1], k);
        b->vel.z += FIXED_MUL(dir[2], k);
    }
}

/* explosion at 'at': hurt everything near by, less with distance and half as much for 'by' */
void func_0602b9f4(ent_t *e, ent_t *by, vec_t *at, int sect, int amount, ent_t *skip, int small)
{
    ent_t *list[100];
    int dists[100];
    vec_t v;
    int i, n, d, hit, range;
    info_t *o;

    range = amount;
    if (small)
        range = amount / 4;
    n = func_0602b7c8(sect, at, (range + 40) << 16, list, dists, 100);
    for (i = 0; i < n; i++) {
        if (list[i] == skip)
            continue;
        if (!func_0602c7d8(e->info, list[i]->info))
            continue;
        d = ((dists[i] - list[i]->info->radius) >> 16) / 2;
        if (d < 0)
            d = 0;
        d = amount - d;
        if (list[i] == by)
            d /= 2;
        hit = func_0602b5c8(at, list[i]->info, &v);
        if (d <= 0)
            continue;
        o = list[i]->info;
        if ((o->flags & 0xa7) == 0xa7)
            continue;
        if (*(int *)list[i] == 0xf20005)
            hurt((body_t *)list[i]->info, e, d / 2, hit ? (int *)&v : 0);
        else
            hurt((body_t *)list[i]->info, e, d, hit ? (int *)&v : 0);
    }
}
