#include "ENT.H"
#include "SPAWN.H"
extern int D_060b1540, D_060c2620;
extern short D_060b0a46, D_060b12d8;
extern info_t *D_06074b74;
extern struct { short a[9]; } *D_060745b4;
extern void func_0602a664(), func_0602bc94(), func_06037694(), func_060376c0(), func_0600adec(), func_0600e3d8(), func_060375b0();

/* floor that drops, faster and faster, and rises again */
void func_06028a88(ent_t *e, int msg, int who)
{
    int v;

    switch (msg) {
    case 4:
        if (S32(e, 20))
            break;
        S16(e, 18) = 1;
        func_0602a664(e, D_060b1540);
        S32(e, 20) = 1;
        S32(e, 32) = 0;
        break;
    case 12:
        if (who != S32(e, 44))
            break;
        S16(e, 18) = 2;
        func_0602a664(e, D_060b1540);
        break;
    case 0:
        switch (S16(e, 18)) {
        case 1:
            if (++S32(e, 20) == 30)
                func_0602bc94(e, D_060b0a46 + 2);
            if (S32(e, 20) > 29) {
                S32(e, 32) -= 0xa000;
                func_06037694(e, S32(e, 32));
                if ((S32(e, 28) >> 16) < -S32(e, 36)) {
                    func_060376c0(e, -S32(e, 36));
                    if (D_06074b74->s72 == D_060745b4[S16(e, 16)].a[5])
                        func_0600adec(-S32(e, 32) >> 1);
                    func_0600e3d8(25);
                    func_0602bc94(e, D_060b12d8);
                    func_0602a664(e, D_060c2620);
                    if (S32(e, 48))
                        func_060375b0(12, S32(e, 48), 0);
                }
            }
            break;
        case 2:
            v = -S32(e, 28) >> 5;
            if (v > 0xa0000)
                v = 0xa0000;
            if (v < 0x10000)
                v = 0x10000;
            func_06037694(e, v);
            if (S32(e, 28) >= 0) {
                func_060376c0(e, 0);
                S32(e, 20) = 0;
                func_0602a664(e, D_060c2620);
                if (S32(e, 44) != -1)
                    func_060375b0(13, S32(e, 44), 0);
            }
            break;
        }
        break;
    }
}
