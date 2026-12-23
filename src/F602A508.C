#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
typedef struct { char pad[16]; short flags, pad2[5]; } sec_t;
extern sec_t *D_060745b8;
extern void func_0602a2c4();

/* make a fixed gun. Kinds 167 and 168 also light up the line they fire along */
ent_t *func_0602a508(int kind)
{
    ent_t *e = (ent_t *)func_0602a7a0(func_0602a2c4, kind, 6);
    vec_t v[2];
    int sect, next, r;

    func_0602a684(e, D_060b1540);
    S16(e, 22) = func_0602a944();
    S16(e, 16) = func_0602a944();
    S16(e, 120) = func_0602a944();
    S16(e, 122) = func_0602a944();
    S32(e, 44) = func_0602a944() << 16;
    S32(e, 48) = (func_0602a944() << 16) + 0xa0000;
    S32(e, 52) = func_0602a944() << 16;
    S32(e, 32) = func_0602a970();
    S32(e, 36) = func_0602a970();
    S32(e, 40) = func_0602a970();
    if (S16(e, 120) == -1 || S16(e, 120) == 0)
        S16(e, 18) = 0;
    else
        S16(e, 18) = 1;
    S16(e, 20) = D_06064950++;
    e->f28 = 0;
    S16(e, 124) = 16;
    S8(e, 24) = 0;
    if (kind == 167 || kind == 168) {
        v[1].x = S32(e, 44);
        v[1].y = S32(e, 48);
        v[1].z = S32(e, 52);
        sect = S16(e, 22);
        do {
            D_060745b8[sect].flags |= 16;
            r = func_0602c734(&S32(e, 32), &v[1], sect, &v[0], &next);
            if (r == 0)
                break;
            v[1].x = v[0].x;
            v[1].y = v[0].y;
            v[1].z = v[0].z;
            sect = next;
        } while (r == 2);
    }
    return e;
}
