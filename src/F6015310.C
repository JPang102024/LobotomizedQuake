#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
#include "FIXED.H"

static __inline__ void friction(info_t *i)
{
    if (i->f48 != 0x10000 && !(i->flags & 0x2000)) {
        i->vel.x = FIXED_MUL(i->vel.x, i->f48);
        if (i->flags & 16)
            i->vel.y = FIXED_MUL(i->vel.y, i->f48);
        i->vel.z = FIXED_MUL(i->vel.z, i->f48);
    }
}

static __inline__ void advance(info_t *i)
{
    if (!(i->flags & 16))
        i->vel.y -= i->f52;
    else
        i->vel.y -= i->f52 >> 1;
    i->pos.x += i->vel.x;
    i->pos.z += i->vel.z;
    i->pos.y += i->vel.y;
}

/* move a body one step, and out of what it runs into; returns what it touched (see func_06014644) */
int func_06015310(info_t *i)
{
    if (!(i->flags & 32)) {
        friction(i);
        advance(i);
    }
    return func_06014644(i);
}
