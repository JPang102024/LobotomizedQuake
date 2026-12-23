#include "ENT.H"
typedef struct { unsigned short v[4]; short pad[9], nx, ny, nz; short pad2[4]; } wall_t;   /* 40 bytes */
extern wall_t *D_0607459c;
extern void func_060125ec();        /* vertex position */
extern int func_0601282c();         /* angle of (x, z) */

/* turn towards the middle of the next wall on the path; returns that point */
vec_t func_06036b2c(ent_t *e)
{
    vec_t v, w;
    wall_t *p;
    int i, d;
    int n = e->path[e->state];

    if ((short)n == -1) {
        e->state = -1;
        v.x = 0;
        return v;
    }
    p = &D_0607459c[(short)n];
    func_060125ec(p->v[0], &w);
    d = ((e->info->pos.x - w.x) >> 16) * (p->nx << 2) + ((e->info->pos.y - w.y) >> 16) * (p->ny << 2)
      + ((e->info->pos.z - w.z) >> 16) * (p->nz << 2);
    if (d <= 0x10000) {
        e->state++;
        v = func_06036b2c(e);
        e->info->f32 = func_0601282c(-p->nx, -p->nz);
        return v;
    }
    v.x = 0;
    v.y = 0;
    v.z = 0;
    for (i = 0; i < 4; i++) {
        func_060125ec(p->v[i], &w);
        v.x += w.x >> 16;
        v.y += w.y >> 16;
        v.z += w.z >> 16;
    }
    v.x <<= 14;
    v.y <<= 14;
    v.z <<= 14;
    e->info->f32 = func_0601282c(v.x - e->info->pos.x, v.z - e->info->pos.z);
    return v;
}
