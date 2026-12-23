/* MERGE: F6013E58 */
/* physics step for a moving object: gravity, then velocity damping */
#include "FIXED.H"

typedef struct {
    int x, y, z;        /* +0x00 */
    int vx, vy, vz;     /* +0x0c */
    char pad[24];
    int drag;           /* +0x30  16.16, 0x10000 = none */
    int gravity;        /* +0x34 */
    int pad38;
    int flags;          /* +0x3c  0x10 = half gravity, 0x2000 = no drag */
} body_t;

/* move a body one step: gravity, half as much in water, then its speed */
void func_06013e20(body_t *o)
{
    if (!(o->flags & 16))
        o->vy -= o->gravity;
    else
        o->vy -= o->gravity >> 1;
    o->x += o->vx;
    o->z += o->vz;
    o->y += o->vy;
}

/* slow a body down by its drag; up and down only in water */
void func_06013e58(body_t *o)
{
    if (o->drag == 0x10000 || (o->flags & 0x2000))
        return;
    o->vx = FIXED_MUL(o->vx, o->drag);
    if (o->flags & 16)
        o->vy = FIXED_MUL(o->vy, o->drag);
    o->vz = FIXED_MUL(o->vz, o->drag);
}
