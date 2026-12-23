typedef struct { short a, first, last; short pad[6]; } area_t;            /* 18 bytes */
typedef struct { short a, v0, v1; short pad[2]; short flags; char pad2[28]; } edge_t;   /* 40 bytes */
typedef struct { short a, b, c, d; } vert_t;                              /* 8 bytes */
typedef struct { char pad[16]; short area; } obj_t;
extern area_t *D_060745b4;
extern short *D_06074588;
extern edge_t *D_0607459c;
extern vert_t *D_060745a0;

/* flag the area's edges that are taller than 79 units */
void func_060284ec(obj_t *o)
{
    int i;
    edge_t *e;
    int k;

    for (i = D_060745b4[o->area].first; i <= D_060745b4[o->area].last; i++) {
        k = D_06074588[i];
        e = &D_0607459c[k];
        if (e->flags & 0x20) {
            if (D_060745a0[(unsigned short)e->v0].b - D_060745a0[(unsigned short)e->v1].b <= 79)
                e->flags |= 0x1000;
            else
                e->flags &= 0xefff;
        }
    }
}
