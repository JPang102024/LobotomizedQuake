#include "ENT.H"
#include "FIXED.H"
typedef struct { int first, f4, n, f12, scale; vec_t mid, size; int pad[2]; } model_t;     /* 52 bytes */
typedef struct { int pad[21]; } body_t;          /* 84 bytes */
extern int D_0607e068;
extern ent_t *D_0607e0d0[];
extern short *D_060b0a0c;
extern v8_t *D_060b0a30, *D_060b0a1c;
extern model_t *D_060b09f8;
extern body_t D_06074cc0[];
extern short D_0607f0c0;
extern int abs(int);
extern void func_0602a7c4();

static __inline__ void advance(info_t *i)
{
    if (!(i->flags & 16))
        i->vel.y -= i->f52;
    else
        i->vel.y -= i->f52 >> 1;
    i->pos.x += i->vel.x;
    i->pos.z += i->vel.z;
    i->pos.y += i->vel.y;
}

/* body a against the boxes of the moving models: ride on them, or be pushed out */
int func_06013ec4(info_t *a)
{
    vec_t d, c;
    int i, j, n, ret, k, dd, len, push, sx, sy, sz;
    ent_t *e;
    model_t *m;

    ret = 0;
    for (i = 0; i < D_0607e068; i++) {
        e = D_0607e0d0[i];
        if (e->info == a)
            continue;
        k = e->info->f40 + D_060b0a0c[e->info->s70];
        for (j = D_060b0a30[k].a; j < D_060b0a30[k + 1].a; j++) {
            n = D_060b0a1c[j].c;
            sx = D_060b09f8[n].size.x;
            sy = D_060b09f8[n].size.y;
            sz = D_060b09f8[n].size.z;
            c.x = D_060b09f8[n].mid.x + e->info->pos.x;
            c.y = D_060b09f8[n].mid.y + e->info->pos.y;
            c.z = D_060b09f8[n].mid.z + e->info->pos.z;
            d.x = a->pos.x - c.x;
            if (abs(d.x) > a->radius + sx)
                continue;
            d.z = a->pos.z - c.z;
            if (abs(d.z) > a->radius + sz)
                continue;
            d.y = a->pos.y - c.y;
            if (abs(d.y) > a->radius + sy)
                continue;
            if ((D_0607e0d0[i]->path[0] & 128) && a->f56)
                func_0602a7c4(a->f56, 10, 1, 0);
            D_0607f0c0 = (body_t *)e->info - D_06074cc0;
            ret = i;
            if (a->flags & 32)
                return ret;
            if (abs(d.x) < sx && abs(d.z) < sz) {
                if (a->pos.y > c.y) {
                    a->pos.y = c.y + sy + a->radius;
                    if (a->vel.y < 0)
                        a->vel.y = 0;
                    a->vel.x += func_0604c5c4(e->info->vel.x, 0x20000);
                    a->vel.z += func_0604c5c4(e->info->vel.z, 0x20000);
                    a->vel.y += func_0604c5c4(e->info->vel.y, 0x20000);
                    advance(a);
                    a->vel.x -= func_0604c5c4(e->info->vel.x, 0x20000);
                    a->vel.z -= func_0604c5c4(e->info->vel.z, 0x20000);
                    a->vel.y -= func_0604c5c4(e->info->vel.y, 0x20000);
                    a->vel.x = FIXED_MUL(a->vel.x, a->f48);
                    a->vel.z = FIXED_MUL(a->vel.z, a->f48);
                    ret |= 0x20000;
                } else if (a->pos.y < c.y) {
                    a->pos.y = c.y - sy - a->radius - 1;
                    if (a->vel.y > 0)
                        a->vel.y = 0;
                }
                continue;
            }
            if (abs(d.y) < sy && abs(d.x) < sx) {
                if (a->pos.z > c.z) {
                    a->pos.z = c.z + sz + a->radius + 1;
                    if (a->vel.z < 0)
                        a->vel.z = 0;
                } else if (a->pos.z < c.z) {
                    a->pos.z = c.z - sz - a->radius - 1;
                    if (a->vel.z > 0)
                        a->vel.z = 0;
                }
                continue;
            }
            if (abs(d.y) < sy && abs(d.z) < sz) {
                if (a->pos.x > c.x) {
                    a->pos.x = c.x + sx + a->radius + 1;
                    if (a->vel.x < 0)
                        a->vel.x = 0;
                } else if (a->pos.x < c.x) {
                    a->pos.x = c.x - sx - a->radius - 1;
                    if (a->vel.x > 0)
                        a->vel.x = 0;
                }
                continue;
            }
            if (a->pos.x > c.x + sx)
                d.x -= sx;
            else if (a->pos.x < c.x - sx)
                d.x += sx;
            else
                d.x = 0;
            if (a->pos.y > c.y + sy)
                d.y -= sy;
            else if (a->pos.y < c.y - sy)
                d.y += sy;
            else
                d.y = 0;
            if (a->pos.z > c.z + sz)
                d.z -= sz;
            else if (a->pos.z < c.z - sz)
                d.z += sz;
            else
                d.z = 0;
            dd = d.x * (d.x >> 16) + d.y * (d.y >> 16) + d.z * (d.z >> 16);
            if (dd > 999 && dd <= a->radius * (a->radius >> 16)) {
                len = func_06012d04(dd, 16);
                d.x = d.x / (len >> 16);
                d.y = d.y / (len >> 16);
                d.z = d.z / (len >> 16);
                push = a->radius - len + 0x10000;
                a->pos.x += FIXED_MUL(d.x, push);
                a->pos.y += FIXED_MUL(d.y, push);
                a->pos.z += FIXED_MUL(d.z, push);
            }
        }
    }
    return ret;
}
