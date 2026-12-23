#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
typedef struct { unsigned short v[4]; short sect, flags, pad[14]; } wall_t;
extern wall_t *D_0607459c;
extern int D_0606494c, D_06074a40[];
extern info_t *D_06074b74;
extern short D_060b1270[];
extern void func_0601df64(), func_0601dd70();

/* wall that opens when the player is near and has the rune */
void func_0602935c(ent_t *m, int msg)
{
    wall_t *w;

    switch (msg) {
    case 0:
        switch (S16(m, 18)) {
        case 0:
            if ((S16(m, 20) & 15) == (D_0606494c & 15)) {
                w = &D_0607459c[S16(m, 16)];
                if (D_06074a40[0] & 16) {
                    if (func_060128ac(D_06074b74->pos.x - S32(m, 24), D_06074b74->pos.y - S32(m, 28), D_06074b74->pos.z - S32(m, 32)) <= 0xc7ffff) {
                        int vol, pan;

                        S16(m, 18) = 1;
                        func_0601df64(&S32(m, 24), &vol, &pan);
                        func_0601dd70(m, D_060b1270[66], vol, pan);
                        w->flags = (w->flags | 2) & ~256;
                    }
                }
            }
            break;
        case 1:
            if ((S16(m, 20) & 15) == (D_0606494c & 15)) {
                w = &D_0607459c[S16(m, 16)];
                if (func_060128ac(D_06074b74->pos.x - S32(m, 24), D_06074b74->pos.y - S32(m, 28), D_06074b74->pos.z - S32(m, 32)) > 0x12c0000) {
                    int vol, pan;

                    S16(m, 18) = 0;
                    func_0601df64(&S32(m, 24), &vol, &pan);
                    func_0601dd70(m, D_060b1270[66] + 1, vol, pan);
                    w->flags = (w->flags & ~2) | 256;
                }
            }
            break;
        }
        break;
    }
}
