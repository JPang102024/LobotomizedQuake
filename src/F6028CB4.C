#include "ENT.H"
#include "SPAWN.H"
#include "MKENT.H"
extern void func_0602bc94(), func_0602bcfc(), func_06037694(), func_060376c0(), func_0601d704();

/* platform that travels between two heights when it is stood on or triggered */
void func_06028cb4(ent_t *e, int msg, int who)
{
    int stop, go, done;

    switch (msg) {
    case 2:
    case 12:
        if (msg == 2 && S16(e, 36) != -1)
            break;
        if (msg == 12 && who != S16(e, 36))
            break;
        if (msg == 2)
            S16(e, 38) = -1;
        S16(e, 34) = 20;
        if (S16(e, 18))
            break;
        S16(e, 18) = 1;
        func_0602a664(e, D_060b1540);
        break;
    case 4:
        if (S16(e, 36) != -1)
            break;
        if (S16(e, 18) == 2)
            break;
        if (S16(e, 18) && S16(e, 34) < 0) {
            S16(e, 34) = -5;
            break;
        }
        S16(e, 34)++;
        if (S16(e, 18))
            break;
        S32(e, 20) = 0;
        S16(e, 18) = 1;
        func_0602a664(e, D_060b1540);
        break;
    case 0:
        switch (S16(e, 18)) {
        case 1:
            stop = 0;
            go = 0;
            if (S16(e, 34) < 0)
                S16(e, 34)++;
            if (++S32(e, 20) > 150) {
                if ((S16(e, 38) == 1) ^ (e->kind == 63))
                    go = 1;
                else
                    stop = 1;
            }
            if (S16(e, 34) > 14)
                go = 1;
            if (go) {
                S16(e, 34) = -5;
                S16(e, 18) = 2;
                func_0602bc94(e, D_060b0a40[3] + 3);
            } else if (stop) {
                S16(e, 18) = 0;
                func_0602a664(e, D_060c2620);
            }
            break;
        case 2:
            done = 0;
            func_0602bcfc(e);
            func_06037694(e, S16(e, 38) * 0xa0000);
            if (S16(e, 38) == -1) {
                if (e->f28 <= -(S16(e, 32) << 16)) {
                    func_060376c0(e, -S16(e, 32));
                    if (e->kind == 62)
                        func_0602a664(e, D_060c2620);
                    done = 1;
                }
            }
            if (S16(e, 38) == 1) {
                if (e->f28 >= 0) {
                    func_060376c0(e, 0);
                    done = 1;
                }
            }
            if (done) {
                S16(e, 18) = 1;
                func_0601d704(e);
                func_0602bc94(e, D_060b0a40[3] + 2);
                S32(e, 20) = 0;
                S16(e, 34) = -5;
                S16(e, 38) = -S16(e, 38);
            }
            break;
        }
        break;
    }
}
