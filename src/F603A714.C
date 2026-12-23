#include "ENT.H"
#include "MKENT.H"
typedef struct { char pad[16]; info_t *info; int pad2[2]; info_t *part[24]; int n, delay; } beam_t;
extern int D_06064c2c[];
extern void func_0603a6ac();
extern int func_060128ac(), func_0602c734();

/* a bolt of lightning in pieces, from one point to another */
beam_t *func_0603a714(int sect, vec_t *from, vec_t *to)
{
    vec_t step;
    int part[24];
    vec_t b, a, d;
    int next, seg, len, cur, n, r, acc, k;
    beam_t *e;

    e = (beam_t *)func_0602a7a0(func_0603a6ac, 241, 1);
    if (!e)
        return 0;
    e->delay = 1;
    func_0602a684(e, D_060b1540);
    len = func_060128ac(to->x - from->x, to->y - from->y, to->z - from->z);
    k = len / 0x200000;
    if (k > 23)
        k = 23;
    if (k <= 0)
        k = 1;
    step.x = (to->x - from->x) / k;
    step.y = (to->y - from->y) / k;
    step.z = (to->z - from->z) / k;
    seg = len / k;
    d.x = to->x - from->x;
    d.y = to->y - from->y;
    d.z = to->z - from->z;
    while (abs(d.x) > 0x80000 || abs(d.y) > 0x80000 || abs(d.z) > 0x80000) {
        d.x >>= 1;
        d.y >>= 1;
        d.z >>= 1;
    }
    a = *from;
    cur = sect;
    n = 0;
    acc = 0;
    do {
        r = func_0602c734(&d, &a, cur, &b, &next);
        if (!r)
            break;
        acc += func_060128ac(b.x - a.x, b.y - a.y, b.z - a.z);
        if (acc >= len)
            break;
        len -= acc;
        while (acc >= seg) {
            acc -= seg;
            if (n > 23)
                break;
            part[n++] = cur;
        }
        a = b;
        cur = next;
    } while (r == 2);
    if (n <= 23)
        part[n++] = next;
    b = *from;
    a = *from;
    e->n = n;
    for (cur = 0; cur < n; cur++) {
        e->part[cur] = (info_t *)func_060134a4(part[cur], 0x10000, 0x10000, 0, 0, 0x20007, e);
        e->part[cur]->pos.x = a.x;
        e->part[cur]->pos.y = a.y;
        e->part[cur]->pos.z = a.z;
        *(unsigned short *)&e->part[cur]->s74 = 0xffff;
        b.x += step.x;
        b.y += step.y;
        b.z += step.z;
        a.x = b.x + ((short)func_0601312c() << 3);
        a.y = b.y + ((short)func_0601312c() << 3);
        a.z = b.z + ((short)func_0601312c() << 3);
        e->part[cur]->f32 = a.x;
        e->part[cur]->f36 = a.y;
        e->part[cur]->f40 = a.z;
    }
    e->info = e->part[0];
    e->part[n - 1]->f32 = to->x;
    e->part[n - 1]->f36 = to->y;
    e->part[n - 1]->f40 = to->z;
    func_0601e784(part[n - 1], to->x, to->y, to->z, D_06064c2c, 0x4000);
    return e;
}
