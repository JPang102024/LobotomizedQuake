extern int abs(int);
typedef struct { int x, y, z; } vec_t;
typedef struct { char pad[16]; vec_t *pos; char pad2[48]; int radius; } ent_t;   /* radius +0x44 */
typedef struct { int x, y, z; int pad[3]; int radius; } probe_t;                /* radius +0x18 */
extern int D_0607e0c4;
extern ent_t *D_0607e070[];

/* index of the first entity whose bounding box touches p, or -1 */
int func_060156c0(probe_t *p)
{
    int i;
    int d[3];

    for (i = 0; i < D_0607e0c4; i++) {
        ent_t *e = D_0607e070[i];

        d[0] = p->x - e->pos->x;
        if (abs(d[0]) > p->radius + e->radius)
            continue;
        d[1] = p->y - e->pos->y;
        if (abs(d[1]) > p->radius + e->radius)
            continue;
        d[2] = p->z - e->pos->z;
        if (abs(d[2]) > p->radius + e->radius)
            continue;
        return i;
    }
    return -1;
}
