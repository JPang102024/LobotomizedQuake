#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { char pad[16]; short kind, state; int f20, f24, h; short tag; } mover_t;
extern void func_0602bc94(), func_0602bcfc(), func_06037694(), func_060376c0(), func_0601d704();

/* part of the level that comes down once, when its signal comes */
void func_0602883c(mover_t *m, int msg, int tag)
{
    switch (msg) {
    case 12:
        if (m->state == 0 && tag == m->tag) {
            m->state = 1;
            func_0602bc94(m, D_060b0a40[3]);
            func_0602a664(m, D_060b1540);
            m->state = 1;
        }
        break;
    case 0:
        func_0602bcfc(m);
        func_06037694(m, -0x80000);
        if (m->h <= 0) {
            func_060376c0(m, 0);
            m->state = 2;
            func_0601d704(m);
            func_0602bc94(m, D_060b0a40[3] + 2);
            func_0602a664(m, D_060c2620);
        }
        break;
    }
}
