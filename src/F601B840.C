#include "ENT.H"
#include "FIXED.H"
typedef struct { short x, y; } pos_t;
typedef struct { short c[4]; } gour_t;
typedef struct { short x0, x1, y0, y1; int z; short s12, flags; int pad[11]; } view_t;    /* 60 bytes */
typedef struct { short a, b, c; char flags, pad; } part_t;
extern view_t D_060a1f90[];
extern short *D_060b0a0c, D_06061b90[], D_06063d66;
extern v8_t *D_060b0a30;
extern part_t *D_060b0a1c;
extern int D_06069254;
extern info_t *D_060b09f4;
extern int func_0604c5c4(), func_0601261c(), func_06016c40(), func_06016854();
extern void func_0604c4e4(), func_0603caa8(), func_060355c0();
extern void func_06035304(short, short, short, short, short *, short *);

/* Draw a thing that is made of flat pictures: most items, shots and explosions, with a round shadow
   on the floor. In o->flags: 4 no shadow, 8 bright for one picture, 0x400000 always bright,
   0x8000 always the same size, 0x10000 cut off at its feet. */
void func_0601b840(info_t *o, int m, vec_t *pos, int sect)
{
    vec_t t, v;
    short r[8];
    pos_t p;
    int j, shade, k, size, scale, dd, h, w, f, pic, type, hh, x, y;

    v.x = o->pos.x;
    v.y = o->pos.y - o->radius;
    v.z = o->pos.z;
    func_0604c4e4(m, &v, &t);
    /* too close or behind the player */
    if (t.z <= 0x1fffff)
        return;
    shade = 0;
    if (o->flags & 8) {
        shade = 5;
        o->flags &= ~8;
    } else if (o->flags & 0x400000)
        shade = 5;
    /* where it is on the screen, and how large */
    func_0603caa8(&t, &p);
    scale = o->f36;
    scale = func_0604c5c4(scale * 160, t.z);
    if (o->flags & 0x8000)
        scale = 0x10000;
    size = scale >> 10;
    /* a monster near the middle of the screen: aim at it. The closest one wins */
    if (o->f56 && ((ent_t *)o->f56)->type == 5 && p.x >= -19 && p.x <= 19) {
        dd = (t.z >> 16) + abs(p.y << 4) + abs(p.x << 4);
        if (dd < D_06069254) {
            D_06069254 = dd;
            D_060b09f4 = o;
        }
    }
    /* the shadow: smaller the higher the thing is, and flatter the lower the player looks at it */
    if (!(o->flags & 4)) {
        pos_t q;
        vec_t g;

        g.x = v.x;
        g.z = v.z;
        g.y = v.y - func_0601261c(o->sect, &v);
        h = (0x800000 - abs(g.y - v.y)) >> 7;
        if (h > 0) {
            func_0604c4e4(m, &g, &t);
            if (t.z > 0x200000 && t.z <= 0x3ffffff) {
                func_0603caa8(&t, &q);
                w = FIXED_MUL(h, scale) * 48;
                hh = FIXED_MUL(w, func_0604c5c4(abs(g.y - pos->y), t.z));
                r[0] = q.x;
                r[1] = q.y;
                r[2] = w >> 16;
                r[3] = hh >> 16;
                func_06035304(0xa00, 33, 0, func_06016c40(0), r, 0);
            }
        }
    }
    if (o->flags & 0x10000) {
        if (p.y < D_060a1f90[sect].y1) {
            r[0] = D_060a1f90[sect].x0 + 160;
            r[1] = D_060a1f90[sect].y0 + 120;
            r[2] = D_060a1f90[sect].x1 + 160;
            r[3] = p.y + 120;
            func_060355c0(r);
        }
    }
    /* its pictures: one or more, each with its own place; 1 and 2 turn it round */
    k = o->f40 + D_060b0a0c[o->s70];
    for (j = D_060b0a30[k].a; j < D_060b0a30[k + 1].a; j++) {
        x = D_060b0a1c[j].a;
        y = D_060b0a1c[j].b;
        r[0] = p.x + (scale * x >> 16);
        r[1] = p.y + (scale * y >> 16);
        r[2] = size;
        r[3] = size;
        f = 0;
        if (D_060b0a1c[j].flags & 1)
            f = 16;
        if (D_060b0a1c[j].flags & 2)
            f |= 32;
        pic = func_06016c40(D_060b0a1c[j].c);
        type = func_06016854(D_060b0a1c[j].c);
        /* pictures of kind 3 and 4 are stored twice as large */
        if (type != 1 && type != 4) {
            gour_t c;

            if (type == 3) {
                r[2] >>= 1;
                r[3] >>= 1;
            }
            /* how bright: its own light, very bright, or normal */
            if (o->flags & 0x80000)
                c.c[0] = o->s74;
            else if (shade == 5)
                *(unsigned short *)&c.c[0] = 0xffff;
            else
                c.c[0] = D_06061b90[16 - shade * 2];
            c.c[1] = c.c[0];
            c.c[2] = c.c[0];
            c.c[3] = c.c[0];
            func_06035304(f | 0x500, 0x14ac, 0, pic, r, c.c);
        } else {
            if (type == 4) {
                r[2] >>= 1;
                r[3] >>= 1;
            }
            func_06035304(f | 0x500, 0x14a0, shade << 8, pic, r, 0);
        }
    }
    /* the whole screen again */
    if (o->flags & 0x10000) {
        r[0] = 0;
        r[1] = 10;
        r[2] = 320;
        r[3] = D_06063d66 + 120;
        func_060355c0(r);
    }
}
