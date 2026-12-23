typedef struct { int id; char pad[36]; int value; } ref_t;
typedef struct { char pad[10]; short flags; char pad2[24]; ref_t *ref; } obj40_t;   /* 40 bytes */
extern obj40_t *D_0607459c;

/* is wall h one that shots go through or into the sky? */
int func_0601e41c(int h)
{
    obj40_t *o;
    ref_t *r;

    if (h & 0x70000) {
        o = &D_0607459c[h & 0xffff];
        r = o->ref;
        if (o->flags & 64)
            return 1;
        if (r && r->id == 0xa40002)
            return r->value;
    }
    return 0;
}
