#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_060b12e8;
extern void func_0602bc94(), func_0601523c(), func_060375b0();

static __inline__ void close_door(ent_t *d)
{
    if (S16(d, 18) == 2) {
        func_0602bc94(d, D_060b12e8);
        S16(d, 18) = 3;
        d->f20 = 0;
        func_0602a664(d, D_060b1540);
    }
}

/* two-step switch / lift */
void func_060291a8(ent_t *d, int msg, int tag)
{
    switch (msg) {
    case 4:
        if (S16(d, 18) == 0) {
            S16(d, 18) = 1;
            d->f20 = 0;
            func_0602a664(d, D_060b1540);
        }
        break;
    case 12:
        if (S16(d, 44) && tag == S16(d, 44))
            close_door(d);
        break;
    case 13:
        if (tag == S32(d, 32))
            close_door(d);
        break;
    case 0:
        switch (S16(d, 18)) {
        case 1:
            func_0601523c(S16(d, 16), 0, (S32(d, 40) - S32(d, 36)) >> 1, 0);
            if (++d->f20 == 2) {
                func_0602a664(d, D_060c2620);
                func_0602bc94(d, D_060b12e8);
                S16(d, 18) = 2;
                func_060375b0(12, S32(d, 32), 0);
                d->f20 = 0;
            }
            break;
        case 3:
            func_0601523c(S16(d, 16), 0, -((S32(d, 40) - S32(d, 36)) >> 1), 0);
            if (++d->f20 == 2) {
                func_0602a664(d, D_060c2620);
                S16(d, 18) = 0;
            }
            break;
        }
        break;
    }
}
