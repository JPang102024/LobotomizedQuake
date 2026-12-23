#include "ENT.H"
#include "SPAWN.H"
extern int D_060b1540, D_060c2620, D_0606494c;
extern short D_060b0a40[];
extern int abs(int);
extern unsigned short func_0601312c();
extern void func_0601358c(), func_0601df28(), func_0603cf40(), func_0602a664();
#define U8(e, o) (*(unsigned char *)((char *)(e) + (o)))

/* wall light: switched, flickering or pulsing */
void func_0603d0ac(ent_t *me, int msg, int who)
{
    ent_t *e = me;

    switch (msg) {
    case 11:
        if ((ent_t *)who == me)
            func_0601358c(e->info);
        break;
    case 12:
        if (e->kind != 233 && e->kind != 238)
            break;
        if (who != U8(e, 26) + 5000)
            break;
        func_0601df28(0, D_060b0a40[1] + 7);
        switch (U8(e, 27)) {
        case 0:
            func_0603cf40(e, 0);
            break;
        case 1:
            func_0603cf40(e, 31);
            break;
        }
        if (e->kind == 238)
            U8(e, 27) = !U8(e, 27);
        break;
    case 5:
        switch (e->kind) {
        case 236:
        case 237:
            if (S32(e, 52) == 0)
                func_0602a664(e, D_060b1540);
            S32(e, 52) = 6;
            break;
        case 232:
        case 235:
            if (++S32(e, 52) & 4)
                func_0603cf40(e, func_0601312c() & 1);
            break;
        case 233:
        case 234:
            break;
        }
        break;
    case 0:
        switch (e->kind) {
        case 236:
            if (S32(e, 52)) {
                func_0603cf40(e, ((D_0606494c >> (D_0606494c & 15)) & 1) ? 0 : 31);
                S32(e, 52)--;
            } else
                func_0602a664(e, D_060c2620);
            break;
        case 237:
            if (S32(e, 52)) {
                func_0603cf40(e, 31 - abs(16 - ((D_0606494c >> 3) & 31)));
                S32(e, 52)--;
            } else
                func_0602a664(e, D_060c2620);
            break;
        }
        break;
    }
}
