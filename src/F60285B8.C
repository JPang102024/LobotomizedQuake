#include "ENT.H"
#include "SPAWN.H"
#include "MKENT.H"
extern void func_06009d00(), func_0602bc94(), func_0602bcfc(), func_06037694(), func_060376c0(), func_0601d704(), func_060375b0(), func_060284ec();
#define LOCKED(k) ((k) >= 54 && (k) <= 57)

/* door that slides open, waits and shuts; some need a key */
void func_060285b8(ent_t *e, int msg, int who)
{
    switch (msg) {
    case 2:
    case 3:
    case 12:
        if (S16(e, 18) == 2)
            break;
        if (msg == 2 && !LOCKED(e->kind) && S16(e, 32) != -1)
            break;
        if (msg == 12 && who != S16(e, 32))
            break;
        if (LOCKED(e->kind)) {
            if (!((func_06008c5c() >> (e->kind - 54)) & 1)) {
                func_06009d00(func_0603488c(3, e->kind - 38));
                break;
            }
        }
        S16(e, 18) = 1;
        func_0602bc94(e, D_060b0a40[3]);
        func_0602a664(e, D_060b1540);
        break;
    case 0:
        switch (S16(e, 18)) {
        case 1:
            if (e->f28 < S16(e, 34) << 16) {
                func_0602bcfc(e);
                func_06037694(e, 0x80000);
            } else {
                func_0601d704(e);
                S16(e, 18) = 2;
                S32(e, 24) = 0;
                if (e->kind == 58)
                    func_0602a664(e, D_060c2620);
            }
            func_060284ec(e);
            break;
        case 2:
            if (S32(e, 24)++ > 128) {
                S16(e, 18) = 3;
                func_0602bc94(e, D_060b0a40[3]);
            }
            break;
        case 3:
            func_0602bcfc(e);
            func_06037694(e, -0x80000);
            if (e->f28 <= 0) {
                func_060376c0(e, 0);
                S16(e, 18) = 0;
                func_0601d704(e);
                func_0602bc94(e, D_060b0a40[3] + 2);
                func_0602a664(e, D_060c2620);
                if (S16(e, 32) != -1)
                    func_060375b0(13, S16(e, 32), 0);
            }
            func_060284ec(e);
            break;
        }
        break;
    }
}
