#include "ENT.H"
#include "FIXED.H"
typedef struct { int pad[21]; } body_t;          /* 84 bytes */
extern body_t D_06074cc0[];
extern short D_0607f0c0;
extern info_t *D_060662cc;
extern int abs(int);

/* bodies a and b touch: stand on it, be pushed out sideways, or hang below it */
void func_0601436c(info_t *a, info_t *b)
{
    vec_t d;
    int r, ay, by, dd, side, len, push, dot;

    if (a->flags & 0x20000000)
        return;
    if (b->flags & 1)
        return;
    d.x = a->pos.x - b->pos.x;
    if (abs(d.x) > (a->s66 + b->s66) << 16)
        return;
    d.z = a->pos.z - b->pos.z;
    if (abs(d.z) > (a->s66 + b->s66) << 16)
        return;
    r = a->s66 + b->s66;
    ay = a->pos.y - a->radius;
    by = b->pos.y - b->radius;
    if (ay > by + (b->s64 << 16))
        return;
    if (by > ay + (a->s64 << 16))
        return;
    dd = d.x * (d.x >> 16) + d.z * (d.z >> 16);
    if (dd > (r * r) << 16)
        return;
    D_0607f0c0 = (body_t *)b - D_06074cc0;
    if (a->flags & 32)
        return;
    if (b->flags & 0x40000000)
        return;
    ay = a->pos.y - a->vel.y - a->radius;
    if (ay + (a->s64 << 16) < by + 0x40000)
        side = 0;
    else if (ay > by + (b->s64 << 16) - 0x40000)
        side = 2;
    else
        side = 1;
    if (dd <= 999 && side == 1) {
        if (ay + (a->s64 << 15) > b->pos.y - b->radius + (b->s64 << 15))
            side = 2;
        else
            side = 0;
    }
    switch (side) {
    case 0:
        a->pos.y = by - (a->s64 << 16) + a->radius;
        if (a->vel.y > 0)
            a->vel.y = 0;
        break;
    case 1:
        len = func_06012d04(dd, 16);
        d.x = d.x / (len >> 16);
        d.z = d.z / (len >> 16);
        push = ((a->s66 + b->s66) << 16) - len + 0x10000;
        a->pos.x += FIXED_MUL(d.x, push);
        a->pos.z += FIXED_MUL(d.z, push);
        dot = FIXED_MUL(a->vel.x, d.x) + FIXED_MUL(a->vel.z, d.z);
        if (dot <= 0) {
            a->vel.x -= FIXED_MUL(d.x, dot);
            a->vel.z -= FIXED_MUL(d.z, dot);
        }
        break;
    case 2:
        a->pos.y = b->pos.y - b->radius + (b->s64 << 16) + a->radius;
        if (a->vel.y < 0)
            a->vel.y = 0;
        D_060662cc = b;
        break;
    }
}
