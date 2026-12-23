#include "ENT.H"
typedef struct { short x, y; } pos_t;
typedef struct { unsigned char v[4]; unsigned short pic; } face_t;         /* 6 bytes */
typedef struct { int first, f4, n, f12, scale; vec_t mid, size; int f44, skin; } model_t;   /* 52 bytes */
typedef struct { short face, next; } node_t;
extern short *D_060b0a0c, D_060c3e06;
extern v8_t *D_060b0a30, *D_060b0a1c;
extern model_t *D_060b09f8;
extern face_t *D_060b0a10;
extern pos_t D_060a1140[];
extern int D_060a1790[], D_06063d90, D_06069254;
extern info_t *D_060b09f4;
extern vec_t *func_0603dc40();
extern int func_0603d89c(short);
extern void func_0604c4e4(), func_0603dcb4(), func_0603caa8(), func_0603caf8();
extern void func_060350a8(short, short, short, short, pos_t *, short *);
extern void func_060357c8(short, short, pos_t *, int);

/* twice the area of a face on the screen; less than 0: seen from behind */
static __inline__ int area(pos_t *a, pos_t *b, pos_t *c)
{
    return (b->x - a->x) * (c->y - a->y) - (b->y - a->y) * (c->x - a->x);
}

/* draw a solid model: its faces are sorted by depth into 128 slots and drawn from the back */
void func_0601c214(info_t *o, void *m)
{
    node_t node[420];
    short head[128];
    vec_t t;
    pos_t p[4];
    vec_t v;
    pos_t c;
    int mdl, skin;
    vec_t *verts;
    face_t *faces;
    int base, i, n, j, q;
    unsigned z;

    mdl = D_060b0a1c[D_060b0a30[o->f40 + D_060b0a0c[o->s70]].a].c;
    v.x = o->pos.x - D_060b09f8[mdl].mid.x;
    v.y = o->pos.y - D_060b09f8[mdl].mid.y - o->radius;
    v.z = o->pos.z - D_060b09f8[mdl].mid.z;
    func_0604c4e4(m, &v, &t);
    base = -0x800000 + t.z;
    base <<= 2;
    if (abs(t.x) > D_060a1790[mdl] * 2 + t.z || abs(t.y) > D_060a1790[mdl] * 2 + t.z || t.z < -D_060a1790[mdl]) {
        func_0603dc40(o);
        func_0603dcb4(o);
        return;
    }
    if (o->f56 && D_06063d90 && ((((ent_t *)o->f56)->type == 5 && *(short *)(o->f56 + 28) > 0) || ((ent_t *)o->f56)->kind == 70 || ((ent_t *)o->f56)->kind == 74)) {
        func_0603caa8(&t, &c);
        if (t.z > 0x100000 && c.x >= -14 && c.x <= 14 && c.y >= -79 && c.y <= 99) {
            int dd = (t.z >> 16) + abs(c.y << 4) + abs(c.x << 4);
            if (dd < D_06069254) {
                D_06069254 = dd;
                D_060b09f4 = o;
            }
        }
    }
    if (o->flags & 8) {
        func_0603dc40(o);
        func_0603dcb4(o);
        o->flags &= ~8;
        return;
    }
    *(volatile char *)0xfffffe92 = 16;
    *(volatile char *)0xfffffe92 = 1;
    {
        int *h = (int *)head;

        q = 64;
        do
            *h++ = -1;
        while (--q);
    }
    skin = D_060b09f8[mdl].skin;
    faces = D_060b0a10 + D_060b09f8[mdl].f4;
    verts = func_0603dc40(o);
    q = D_060b09f8[mdl].n;
    func_0603caf8(verts, D_060a1140, q);
    n = 0;
    for (i = 0; i < D_060b09f8[mdl].f12; i++) {
        pos_t *a, *b, *c;
        int k;

        k = faces[i].v[0];
        a = &D_060a1140[k];
        z = verts[k].z;
        k = faces[i].v[1];
        b = &D_060a1140[k];
        z += verts[k].z;
        k = faces[i].v[2];
        z += verts[k].z;
        k = faces[i].v[3];
        c = &D_060a1140[k];
        z += verts[k].z;
        q = area(a, b, c);
        if (q > 2) {
            k = ((z - base) >> 19) & 127;
            node[n].face = i;
            node[n].next = head[k];
            head[k] = n;
            n++;
        }
    }
    if (D_060a1790[mdl] <= 0x7fffff && t.z > D_060a1790[mdl] + 0x200000) {
        face_t *f = D_060b0a10 + D_060b09f8[skin].f4;

        for (j = 127; j >= 0; j--) {
            for (i = head[j]; i != -1; i = node[i].next) {
                unsigned short pic;

                z = node[i].face;
                for (q = 0; q < 4; q++)
                    p[q] = D_060a1140[faces[z].v[q]];
                pic = f[z].pic;
                if (!(pic & 0x8000))
                    do {        /* the empty loop changes which registers the compiler picks */
                        func_060350a8(0, 0x14c8, func_0603d89c(f[z].pic), pic + D_060c3e06, p, 0);
                    } while (0);
                else
                    func_060357c8(0x14c0, pic | 0x8000, p, 0);
            }
        }
    } else {
        face_t *f = D_060b0a10 + D_060b09f8[skin].f4;
        int k;

        for (j = 127; j >= 0; j--) {
            for (i = head[j]; i != -1; i = node[i].next) {
                int near, off;

                z = node[i].face;
                near = 0;
                off = 0;
                for (q = 0; q < 4; q++) {
                    k = faces[z].v[q];
                    if (verts[k].z <= 0x1fffff)
                        near++;
                    if (D_060a1140[k].x < -160 || D_060a1140[k].x > 160 || D_060a1140[k].y < -120 || D_060a1140[k].y > 120)
                        off++;
                    p[q] = D_060a1140[k];
                }
                if (near <= 3 && off <= 3) {
                    unsigned short pic = f[z].pic;

                    if (!(pic & 0x8000))
                        func_060350a8(0, 0x14c8, func_0603d89c(f[z].pic), pic + D_060c3e06, p, 0);
                    else
                        func_060357c8(0x14c0, pic | 0x8000, p, 0);
                }
            }
        }
    }
    func_0603dcb4(o);
}
