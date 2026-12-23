#include "ENT.H"
#include "SPAWN.H"
extern short *D_060b0a0c, *D_060b0a20;
extern v8_t *D_060b0a30, *D_060b0a1c;
extern int D_060c2620, D_060b1540;
extern void func_0602a664(), func_0601e044(), func_060375b0();

/* show the next picture; 0x4000 when the stage's last one has been shown */
static __inline__ int step(ent_t *e)
{
    int r, f;

    if (S32(e, 24)) {
        f = D_060b0a0c[S16(e, 30)] + S16(e, 28);
        *(char *)S32(e, 24) = D_060b0a1c[D_060b0a30[f].a].c;
        if (D_060b0a30[f].c != -1)
            func_0601e044(e, &S32(e, 52), D_060b0a30[f].c);
        S16(e, 28)++;
        r = 0;
        if (f + 1 >= D_060b0a0c[S16(e, 30) + 1]) {
            S16(e, 28) = 0;
            r = 0x4000;
        }
    } else
        r = 0x4000;
    return r;
}

/* wall button: can be pushed, shot or worked by another object */
void func_0603b7f8(ent_t *e, int msg, int who)
{
    int r;
    vec_t *p;

    switch (msg) {
    case 12:
        if (S16(e, 18) == 1)
            break;
        if (S16(e, 40 + S16(e, 48) * 2) == 0)
            break;
        if (S16(e, 40 + S16(e, 48) * 2) != who)
            break;
        S16(e, 18) = 1;
        S16(e, 30) = D_060b0a20[e->kind] + S16(e, 48) * 2 + 1;
        S16(e, 28) = 0;
        func_0602a664(e, D_060b1540);
        S8(e, 64) = 1;
        break;
    case 2:
    case 3:
    case 4:
    case 22:
        p = (vec_t *)who;
        if (S16(e, 18) == 1)
            break;
        if (msg == 22 || msg == 3 || msg == 4)
            if (!((S16(e, 66) >> S16(e, 48)) & 1))
                break;
        if (msg == 2)
            if (!((S16(e, 66) >> S16(e, 48)) & 16))
                break;
        if (msg == 2 && S32(e, 24)) {
            if (func_060128ac(p->x - S32(e, 52), p->y - S32(e, 56), p->z - S32(e, 60)) > 0x280000)
                break;
        }
        S16(e, 18) = 1;
        S16(e, 30) = D_060b0a20[e->kind] + S16(e, 48) * 2 + 1;
        S16(e, 28) = 0;
        func_0602a664(e, D_060b1540);
        break;
    case 0:
        r = step(e);
        switch (S16(e, 18)) {
        case 1:
            if (r & 0x4000) {
                S16(e, 48) = (S16(e, 48) + 1) % 2;
                S16(e, 30) = D_060b0a20[e->kind] + S16(e, 48) * 2;
                S16(e, 28) = 0;
                if (S8(e, 64) == 0 && S16(e, 32 + S16(e, 48) * 2))
                    func_060375b0(12, S16(e, 32 + S16(e, 48) * 2), 0);
                S16(e, 18) = 0;
                S8(e, 64) = 0;
            }
            break;
        case 0:
            if (r & 0x4000)
                S16(e, 28) = 0;
            break;
        }
        if (!S32(e, 24) || D_060b0a0c[S16(e, 30)] == D_060b0a0c[S16(e, 30) + 1] - 1)
            func_0602a664(e, D_060c2620);
        break;
    }
}
