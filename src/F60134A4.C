#include "FIXED.H"
typedef struct ent {
    int x, y, z;            /* 0 */
    int f12, f16, f20;      /* 12 */
    int radius, radius2;    /* 24 */
    int f32, f36, f40;      /* 32 */
    struct ent *next;       /* 44 */
    int f48, f52, f56;      /* 48 */
    int flags;              /* 60 */
    short height, half;     /* 64 */
    short type, s70, s72;   /* 68 */
    short pad;
    int f76, f80;           /* 76 */
} ent_t;
typedef struct { short a, b, c, d, e; char pad[6]; short flags; char pad2[10]; } obj_t;   /* 28 bytes */
extern ent_t *D_0607e100;
extern ent_t *D_0607e120[];
extern obj_t *D_060745b8;

/* take an entity from the free list and link it into object 'type' */
ent_t *func_060134a4(int type, int radius, int a, int b, int s70, int flags, int c)
{
    ent_t *e = D_0607e100;

    if (e == 0)
        return 0;
    D_0607e100 = e->next;
    e->f12 = 0;
    e->f16 = 0;
    e->f20 = 0;
    e->radius = radius;
    e->radius2 = FIXED_MUL(radius, radius);
    e->type = type;
    e->f32 = 0;
    e->f56 = c;
    e->f48 = a;
    e->f52 = b;
    e->s70 = s70;
    e->f36 = 0xbb80;
    e->s72 = -1;
    e->f40 = 0;
    e->next = D_0607e120[type];
    D_0607e120[type] = e;
    e->x = 0;
    e->y = 0;
    e->z = 0;
    e->f76 = 0;
    e->f80 = 0;
    e->flags = flags | 0x100;
    if (D_060745b8[type].flags & 1)
        e->flags |= 16;
    e->x = D_060745b8[type].c << 16;
    e->y = D_060745b8[type].d << 16;
    e->z = D_060745b8[type].e << 16;
    e->height = (radius >> 16) * 2;
    e->half = radius >> 16;
    return e;
}
