#include "ENT.H"
typedef struct { unsigned short v[4]; short sect, flags, pad[7], nx, ny, nz; int d; int *obj; } wall_t;   /* 40 bytes */
extern info_t *D_0607e120[1000];
extern sector_t *D_060745b8;
extern wall_t *D_0607459c;

/* list the monsters within range of pos, sector by sector; returns how many */
int func_0602b7c8(int sect, vec_t *pos, int range, ent_t **list, int *dists, int max)
{
    char seen[1000];
    vec_t v;
    int done, i, j, k, n, d;
    info_t *o;

    for (k = 0; k < 1000; k++)
        seen[k] = 0;
    seen[sect] = 1;
    n = 0;
    do {
        done = 1;
        for (i = 0; i < 1000; i++) {
            if (seen[i] != 1)
                continue;
            for (o = D_0607e120[i]; o; o = o->next) {
                if (o->f56 && ((ent_t *)o->f56)->type != 100 && ((ent_t *)o->f56)->type == 5) {
                    d = func_0601287c(o->pos.x - pos->x, o->pos.y - pos->y, o->pos.z - pos->z) << 16;
                    if (d <= range) {
                        list[n] = (ent_t *)o->f56;
                        if (dists)
                            dists[n] = d;
                        n++;
                        if (n >= max)
                            return n;
                    }
                }
            }
            for (j = D_060745b8[i].first; j <= D_060745b8[i].last; j++) {
                if (D_0607459c[j].sect == -1)
                    break;
                func_060125ec(D_0607459c[j].v[0], &v);
                v.x = pos->x - v.x;
                v.y = pos->y - v.y;
                v.z = pos->z - v.z;
                d = func_060177b8(&v, &D_0607459c[j].nx);
                if (d < range && !seen[D_0607459c[j].sect]) {
                    seen[D_0607459c[j].sect] = 1;
                    done = 0;
                }
            }
            seen[i] = 2;
        }
    } while (!done);
    return n;
}
