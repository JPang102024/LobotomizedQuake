#include "ENT.H"
#include "FIXED.H"
typedef struct { unsigned short v[4]; short next, flags, len, pad[6], nx, ny, nz; int d; void *obj; } wall_t;   /* 40 bytes */
typedef struct { short a[8], flags, pad[5]; } sect_t;     /* 28 bytes */
extern v8_t *D_060745a0;
extern sect_t *D_060745b8;
extern wall_t *D_060662c8;
extern int D_0607e0c8, D_0607e110;
extern info_t *D_06074b74;
extern void func_0602a7c4();
#define SQ(x) ((x) * (x))

/* Does body a touch wall or floor w of a sector? If so push it out, and take away the speed it has
   into the wall. A wall with w->next is an opening to that sector; going through one changes sector.
   w->nx, ny, nz say which way it faces; ny is 0 for an upright wall. */
int func_060135c0(wall_t *w, info_t *a, int sect)
{
    vec_t v, c;
    int d, e, ex, ey, y0, y1, hit, dd, len, push, t;

    func_060125ec(w->v[0], &v);
    /* d = how far away the body's middle is; done if that is more than its size */
    d = ((a->pos.x - v.x) >> 16) * (w->nx << 2) + ((a->pos.y - v.y) >> 16) * (w->ny << 2) + ((a->pos.z - v.z) >> 16) * (w->nz << 2);
    if (d - a->radius > 0)
        return 0;
    if (w->next != -1 && d > a->radius - 0x10000)
        return 0;
    /* the surface of water */
    if ((w->flags & 0x200) || (w->ny && w->next != -1 && (D_060745b8[w->next].flags & 1)))
        a->flags |= 16;
    /* an upright wall: is the body next to it, or beyond one of its edges? */
    if (!w->ny) {
        hit = 0;
        if (d < -0x10000 && w->next == -1)
            D_060662c8 = w;
        /* e = how far along the wall; y0 and y1 = top and bottom of the wall there */
        e = -((a->pos.x - v.x) >> 16) * (w->nz << 2) + ((a->pos.z - v.z) >> 16) * (w->nx << 2);
        if (e >= w->len << 16) {
            ex = e - (w->len << 16);
            y0 = D_060745a0[w->v[1]].b << 16;
            y1 = D_060745a0[w->v[2]].b << 16;
            hit = 1;
        } else if (e < 0) {
            ex = e;
            y0 = D_060745a0[w->v[0]].b << 16;
            y1 = D_060745a0[w->v[3]].b << 16;
            hit = 1;
        } else {
            ex = 0;
            y0 = (D_060745a0[w->v[0]].b << 16) + (D_060745a0[w->v[1]].b - D_060745a0[w->v[0]].b) * (e / w->len);
            y1 = (D_060745a0[w->v[3]].b << 16) + (D_060745a0[w->v[2]].b - D_060745a0[w->v[3]].b) * (e / w->len);
        }
        if (a->pos.y > y0) {
            ey = y0 - a->pos.y;
            hit = 1;
        } else if (a->pos.y < y1) {
            ey = y1 - a->pos.y;
            hit = 1;
        } else
            ey = 0;
        /* beyond an edge: use the nearest point of the wall, so it slides round corners */
        if (hit) {
            dd = SQ(d >> 16) + SQ(ex >> 16) + SQ(ey >> 16);
            /* an opening that it is going through */
            if (w->next != -1 && d < 0 && sect == a->sect && !(w->flags & a->flags & 0x1f00)) {
                if (D_0607e0c8 < -2000 << 16) {
                    D_0607e0c8 = -2000 << 16;
                    D_0607e110 = w->next;
                }
            }
            if (dd > a->radius2 >> 16)
                return 0;
            /* this wall does not stop this kind of body */
            if (!(w->flags & a->flags & 0x1f00))
                return 1;
            /* push it straight away from that point */
            c.x = a->pos.x + (ex >> 16) * (w->nz << 2) - (d >> 16) * (w->nx << 2);
            c.z = a->pos.z - (ex >> 16) * (w->nx << 2) - (d >> 16) * (w->nz << 2);
            c.y = a->pos.y + ey;
            c.x = a->pos.x - c.x;
            c.y = a->pos.y - c.y;
            c.z = a->pos.z - c.z;
            len = func_06012d04((c.x >> 16) * c.x + (c.y >> 16) * c.y + (c.z >> 16) * c.z, 16);
            c.x = c.x / (len >> 16);
            c.y = c.y / (len >> 16);
            c.z = c.z / (len >> 16);
            do {
                push = a->radius - len;
            } while (0);
            a->pos.x += FIXED_MUL(c.x, push);
            a->pos.y += FIXED_MUL(c.y, push);
            a->pos.z += FIXED_MUL(c.z, push);
            /* moving away from it already? */
            push = func_0604c604(&a->vel, &c);
            if (push > 0)
                return 0;
            /* the player walks against it: tell the door or button */
            if (a == D_06074b74 && w->obj)
                func_0602a7c4(w->obj, 22, 0, 0);
            /* things that bounce. Here the original does the same for both, unlike below */
            if (a->flags & 0x4000) {
                a->vel.x -= FIXED_MUL(c.x, push);
                a->vel.y -= FIXED_MUL(c.y, push);
                a->vel.z -= FIXED_MUL(c.z, push);
                return 1;
            } else {
                a->vel.x -= FIXED_MUL(c.x, push);
                a->vel.y -= FIXED_MUL(c.y, push);
                a->vel.z -= FIXED_MUL(c.z, push);
                return 1;
            }
        }
    }
    /* open: remember the sector behind it if the body is past the wall */
    if (!(w->flags & a->flags & 0x1f00)) {
        if (w->ny) {
            if (d >= 0)
                return 1;
            d -= 300 << 16;
        }
        if (d >= 0)
            return 1;
        if (d > D_0607e0c8) {
            D_0607e110 = w->next;
            D_0607e0c8 = d;
        }
        return 1;
    }
    /* solid: push it out */
    t = func_060177b8(&a->vel, &w->nx);
    push = a->radius - d;
    a->pos.x += FIXED_MUL(w->nx << 2, push);
    a->pos.y += FIXED_MUL(w->ny << 2, push);
    a->pos.z += FIXED_MUL(w->nz << 2, push);
    /* take away the speed into the wall; twice as much for things that bounce */
    if (t < 0) {
        if (a->flags & 0x4000)
            t += t;
        a->vel.x -= FIXED_MUL(w->nx << 2, t);
        a->vel.y -= FIXED_MUL(w->ny << 2, t);
        a->vel.z -= FIXED_MUL(w->nz << 2, t);
        if (a == D_06074b74 && w->obj)
            func_0602a7c4(w->obj, 22, 0, 0);
    }
    return 1;
}
