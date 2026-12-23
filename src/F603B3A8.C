#include "ENT.H"
#include "SPAWN.H"
#include "MKENT.H"
extern ent_t *func_0602a7a0();
extern void func_0603ac94(), func_0603773c(), func_060376ec(), func_06037694();

/* platform that moves along one axis, set up from the parameter stream */
ent_t *func_0603b3a8(int id)
{
    ent_t *e = func_0602a7a0(func_0603ac94, 146, 3);
    int moved, d;

    func_0602a684(e, D_060b1540);
    func_0602a8c0(id, e);
    S16(e, 16) = id;
    S16(e, 18) = 0;
    S32(e, 20) = 0;
    S16(e, 54) = 0;
    S32(e, 28) = 0;
    S16(e, 56) = 1;
    S16(e, 36) = func_0602a944();
    S16(e, 38) = func_0602a944();
    S16(e, 40) = func_0602a944();
    S16(e, 42) = func_0602a944();
    S16(e, 46) = func_0602a944();
    S16(e, 48) = func_0602a944();
    S16(e, 50) = func_0602a944();
    S16(e, 52) = func_0602a944();
    S16(e, 44) = func_0602a944();
    S8(e, 84) = S16(e, 44) != 0;
    moved = func_0602a944();
    S32(e, 60) = func_0602a970();
    S16(e, 64) = func_0602a944();
    S16(e, 66) = func_0602a944();
    S16(e, 68) = func_0602a944();
    S16(e, 70) = func_0602a944();
    S16(e, 72) = func_0602a944();
    S16(e, 74) = func_0602a944();
    S16(e, 32) = func_0602a944();
    S32(e, 80) = 0;
    d = func_0602a944();
    switch (S16(e, 36)) {
    case 0:
    case 2:
        func_0603773c(e, d << 16);
        break;
    case 1:
    case 3:
        func_060376ec(e, d << 16);
        break;
    case 4:
    case 5:
        func_06037694(e, d << 16);
        break;
    }
    S32(e, 28) = 0;
    if (S16(e, 36) == 0 || S16(e, 36) == 3 || S16(e, 36) == 5) {
        S32(e, 28) = 0;
        S16(e, 34) = 1;
    } else {
        S32(e, 28) = S16(e, 32) << 16;
        S16(e, 34) = -1;
    }
    if (moved) {
        S16(e, 18) = 2;
        switch (S16(e, 36)) {
        case 0:
        case 2:
            func_0603773c(e, S16(e, 34) * (S16(e, 32) << 16));
            break;
        case 1:
        case 3:
            func_060376ec(e, S16(e, 34) * (S16(e, 32) << 16));
            break;
        case 4:
        case 5:
            func_06037694(e, S16(e, 34) * (S16(e, 32) << 16));
            break;
        }
        S16(e, 34) = -S16(e, 34);
    }
    S16(e, 76) = S16(e, 18);
    if (S16(e, 18) == 2 && S16(e, 40) == 0) {
        S16(e, 54) = 1;
        func_0602a684(e, D_060c2620);
    }
    if (S16(e, 18) == 0 && S16(e, 42) == 0) {
        S16(e, 54) = 1;
        func_0602a684(e, D_060c2620);
    }
    return e;
}
