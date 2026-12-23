#include "ENT.H"
typedef struct { unsigned short v[4]; short next, flags, len, quad, a16, a18, a20; unsigned short a22, a24; short nx, ny, nz; int d; void *obj; } wall_t;   /* 40 bytes */
typedef struct { void *obj; short x, y, z, pad, first, last, flags, pad2[5]; } sect_t;     /* 28 bytes */
extern sect_t *D_060745b8;
extern wall_t *D_0607459c, *D_0607e108, *D_0607e104, *D_060662c8;
extern int D_0607e0c8, D_0607e110, D_0607e0fc, D_0607e0f8, D_0607e11c, D_060662d0, D_0607e0cc, D_0607e10c;
extern short *D_0607e0c0;
extern short D_0607e06c, D_0607f0c0, D_060b0a40[];
extern info_t *D_060662cc, *D_0607e120[], *D_06074b74;
extern void func_06013af0(), func_06013c94(), func_0601436c(), func_0600adec(), func_0602a7c4(), func_0601df64(), func_0601dd70(), func_0603eb6c();

/* try the walls and floors of sector n, but only those that stop this kind of body */
static __inline__ void walls(int n, info_t *i)
{
    sect_t *s = &D_060745b8[n];
    int k;
    int j;

    for (j = s->first; j <= s->last; j++) {
        k = j;
        if (!(i->flags & D_0607459c[k].flags & 0x1f00))
            continue;
        if (((unsigned short)D_0607459c[k].flags >> 14) & 1)
            func_06013af0(&D_0607459c[k], i, n);
        else if (func_060135c0(&D_0607459c[k], i, n))
            D_0607e06c = j;
    }
}

/* take i out of the list of its sector */
static __inline__ void unlink(info_t *i)
{
    info_t *p = 0, *q;

    for (q = D_0607e120[i->sect]; i != q; q = q->next)
        p = q;
    if (!p)
        D_0607e120[i->sect] = i->next;
    else
        p->next = i->next;
}

/* the sound and the drops of something that falls into water or comes out of it */
static __inline__ void splash(info_t *i, int snd)
{
    int n, v, r;

    if (i->radius > 0x10000) {
        func_0601df64(i, &n, &v);
        r = i->radius >> 16;
        if (r <= 47)
            n += 60 - r;
        if (n <= 255)
            func_0601dd70(0, snd, n, v);
    }
    func_0603eb6c(i, i->sect, 1, i->radius >> 16);
}

/* Move body a out of everything it has run into. First collect the sectors it touches, then try
   their walls, the moving models and the other bodies in them, and last the floor and the ceiling.
   Returns what it touched: 0x10000 ceiling, 0x20000 floor, 0x40000 wall, 0x80000 another body,
   and in the low half the number of that wall or body.
   a->s72 is the sector it stands on, -1 in the air. In a->flags: 16 in water, 32 walls do not stop
   it, 0x4000 it bounces, 0x800000 it is on the ground. */
int func_06014644(info_t *a)
{
    short list[26];
    int count, wet, floor, ceil, hit, i, d, r;
    info_t *o;

    /* nothing found yet: D_0607e110 = the sector it ends up in, D_0607e108 and D_0607e0f8 = floor and
       its height, D_0607e104 and D_0607e10c = ceiling and its height */
    D_0607e0c8 = -3000 << 16;
    D_0607e110 = a->sect;
    D_0607e0fc = 0;
    D_0607e0cc = 0;
    D_0607e0c0 = 0;
    D_0607e108 = 0;
    D_0607e104 = 0;
    D_0607e06c = -1;
    floor = ceil = -1;
    /* the sectors it is in or reaches into; the list grows while it is being read */
    list[0] = a->sect;
    count = 1;
    D_060662cc = 0;
    wet = a->flags & 16;
    a->flags &= ~0x800000;
    if (wet) {
        a->flags &= ~16;
        D_060662d0 = 0x10000;
    } else
        D_060662d0 = 0x200000;
    D_060662c8 = 0;
    if (!(a->flags & 32))
        walls(a->sect, a);
    for (i = 0; i < count; i++)
        func_06013c94(list[i], a, list, &count);
    if (D_0607e110 == a->sect && D_060662c8 && D_0607e06c == -1)
        D_0607e06c = D_060662c8 - D_0607459c;
    D_0607f0c0 = -1;
    /* the moving models, then the other bodies */
    hit = func_06013ec4(a);
    for (i = 0; i < count; i++) {
        for (o = D_0607e120[list[i]]; o; o = o->next) {
            if (o != a)
                func_0601436c(a, o);
        }
    }
    if (!(a->flags & 32)) {
        i = 0;
        if (D_0607f0c0 == -1)
            i = 1;
        for (; i < count; i++)
            walls(list[i], a);
        /* the floor. d is how deep it has sunk in */
        if (D_0607e0fc) {
            d = a->radius + D_0607e0f8 - a->pos.y;
            /* the player floats 8 units above it, and stays on the ground when walking down stairs */
            if (a == D_06074b74) {
                d += 0x80000;
                if (d > 0 || (D_0607e0fc == 2 && a->s72 != -1 && d > (-4 << 16) && a->vel.y <= 0)) {
                    /* go up a small step smoothly: one eighth of the way each time */
                    if (a->vel.y < (-1 << 16) || d <= 0xffff || D_0607e108->ny <= 14999 || D_0607f0c0 != -1)
                        a->pos.y += d;
                    else
                        a->pos.y += d >> 3;
                    floor = D_0607e108 - D_0607459c;
                    /* landing: perhaps hurt, and tell the floor (it may be a lift or a switch) */
                    if (a->vel.y < 0) {
                        func_0600adec(-a->vel.y);
                        a->vel.y = 0;
                        if (D_0607e108->obj && !(D_0607e108->flags & 0x200))
                            func_0602a7c4(D_0607e108->obj, 4, 0, 0);
                    }
                    a->s72 = D_0607e11c;
                } else
                    a->s72 = -1;
            } else if (d > 0) {
                a->pos.y += d;
                floor = D_0607e108 - D_0607459c;
                if (a->vel.y < 0) {
                    if (a->flags & 0x4000)
                        a->vel.y = -a->vel.y;
                    else
                        a->vel.y = 0;
                }
                a->s72 = D_0607e11c;
            } else
                a->s72 = -1;
        } else
            a->s72 = -1;
        /* floors of lava (128), and holes with the sky under them (64) */
        if (a->s72 != -1 && (D_0607e108->flags & 128))
            a->flags |= 16;
        else if (a->s72 != -1 && (D_0607e108->flags & 64))
            a->flags |= 16;
        if (a->s72 == -1 && D_060662cc)
            a->s72 = -2;
        /* the ceiling */
        if (D_0607e0cc) {
            int top = D_0607e10c - a->radius;

            if (a->pos.y > top) {
                /* floor and ceiling both: squeezed. 30 harm if the ceiling is something that moves */
                if (floor != -1) {
                    a->pos.y = (D_0607e10c + D_0607e0f8) >> 1;
                    if (D_0607e104->obj && a->f56 && D_0607e10c - D_0607e0f8 < a->radius + (a->radius >> 1))
                        func_0602a7c4(a->f56, 10, 30, D_0607e104->obj);
                } else
                    a->pos.y = top;
                ceil = D_0607e104 - D_0607459c;
                if (a->vel.y > 0)
                    a->vel.y = 0;
                if (a == D_06074b74 && D_0607e104->obj)
                    func_0602a7c4(D_0607e104->obj, 3, 0, 0);
            }
        }
        /* gone into another sector: change lists, and tell the sector if it was the player */
        if (D_0607e110 != a->sect) {
            unlink(a);
            a->next = D_0607e120[D_0607e110];
            D_0607e120[D_0607e110] = a;
            a->sect = D_0607e110;
            if (a == D_06074b74 && D_060745b8[D_0607e110].obj)
                func_0602a7c4(D_060745b8[D_0607e110].obj, 1, 0, 0);
        }
        if (D_060745b8[a->sect].flags & 1)
            a->flags |= 16;
        /* into or out of the water */
        if (!wet && (a->flags & 16))
            splash(a, D_060b0a40[0] + 3);
        else if (wet && !(a->flags & 16))
            splash(a, D_060b0a40[0] + 4);
    }
    /* put the answer together */
    r = 0;
    if (floor != -1) {
        r = floor | 0x20000;
        a->flags |= 0x800000;
    }
    if (ceil != -1)
        r = ((r | 0x10000) & 0xffff0000) | ceil;
    if (D_0607e06c != -1)
        r = ((r | 0x40000) & 0xffff0000) | D_0607e06c;
    if (D_0607f0c0 != -1)
        r = ((r | 0x80000) & 0xffff0000) | D_0607f0c0;
    if ((hit & 0x20000) && a->s72 == -1)
        a->s72 = a->sect;
    return r;
}
