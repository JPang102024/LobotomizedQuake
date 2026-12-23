#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern void func_0602bc94(), func_0602bcfc(), func_06037694(), func_060376c0(), func_0601d704();

/* platform that one signal sends up, and that signal + 10000 sends down */
void func_06028fd4(ent_t *d, int msg, int tag)
{
    int s[2], dir;          /* s[0] = arrived, s[1] = state */
    ent_t *e = d;
    short *p;

    switch (msg) {
    case 12:
        do {
        p = &S16(e, 36);
        if (tag == *p) {
            S16(e, 38) = 1;
            if (S16(e, 18) == 0) {
                S16(e, 18) = 1;
                func_0602bc94(e, D_060b0a40[3] + 3);
                func_0602a664(e, D_060b1540);
            }
        }
        if (tag == S16(e, 36) + 10000) {
            S16(e, 38) = -1;
            if (S16(e, 18) == 0) {
                S16(e, 18) = 1;
                func_0602bc94(e, D_060b0a40[3] + 3);
                func_0602a664(e, D_060b1540);
            }
        }
        } while (0);
        break;
    case 0:
        s[1] = S16(e, 18);
        if (s[1] == 1) {
            func_0602bcfc(e);
            func_06037694(e, S16(e, 38) * 0x50000);
            s[0] = 0;
            if (S16(e, 38) == -1 && e->f28 <= -(S16(e, 32) << 16)) {
                func_060376c0(e, -S16(e, 32));
                s[0] = s[1];
            }
            dir = S16(e, 38);
            if (dir == 1 && e->f28 >= 0) {
                func_060376c0(e, 0);
                s[0] = dir;
            }
            if (s[0]) {
                S16(e, 18) = 0;
                func_0601d704(e);
                func_0602bc94(e, D_060b0a40[3] + 2);
                e->f20 = 0;
                func_0602a664(e, D_060c2620);
            }
        }
        break;
    }
}
