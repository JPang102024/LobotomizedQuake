#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern short D_060b12ea;
extern void func_06037694(), func_060376c0(), func_0600e3d8(), func_0602bc94();

/* part of the level that goes with the talking head: one signal raises it, another lets it fall */
void func_06037a88(ent_t *m, int msg, int tag)
{
    int d;

    switch (msg) {
    case 12:
        if (tag == 0x32084561) {
            S16(m, 18) = 0;
            func_0602a684(m, D_060b1540);
        } else if (tag == 0x115560d5) {
            S16(m, 18) = 1;
            S32(m, 36) = 0;
            func_0602a684(m, D_060b1540);
        }
        break;
    case 0:
        switch (S16(m, 18)) {
        case 0:
            d = ((int)m->f32 << 16) >> 8;
            if (d <= 0x2ffff)
                d = 0x30000;
            func_06037694(m, d);
            if (m->f28 > (int)m->f32 << 16) {
                func_060376c0(m, m->f32);
                func_0602a684(m, D_060c2620);
            }
            break;
        case 1:
            S32(m, 36) -= 0x2800;
            func_06037694(m, S32(m, 36));
            if (m->f28 < 0) {
                func_060376c0(m, 0);
                func_0600e3d8(20);
                func_0602bc94(m, D_060b12ea);
                func_0602a684(m, D_060c2620);
            }
            break;
        }
        break;
    }
}
