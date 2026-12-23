#include "ENT.H"
#include "SPAWN.H"
typedef struct { short a, b, c, d; } frame_t;
extern short *D_060b0a0c;
extern frame_t *D_060b0a30;
extern int D_060c2620, D_060b1540;
extern void func_06036d28(), func_0602a664(), func_0601e044(), func_060375b0();

/* next frame; 0x4000 when the stage's last one has been shown */
static __inline__ int step(ent_t *e)
{
    int r, f = D_060b0a0c[e->info->s70] + e->info->f40;

    if (D_060b0a30[f].c != -1)
        func_0601e044(e, &S32(e, 44), D_060b0a30[f].c);
    S16(e, 36)++;
    r = 0;
    if (f + 1 >= D_060b0a0c[S16(e, 38) + 1]) {
        S16(e, 36) = 0;
        r = 0x4000;
    }
    return r;
}

/* switch that turns through its stages */
void func_06038630(ent_t *e, int msg, int who)
{
    int r;

    switch (msg) {
    case 13:
        if (S16(e, 24) != 2)
            break;
        if (who != S16(e, 40))
            break;
        S16(e, 24) = 3;
        S16(e, 38)--;
        S16(e, 36) = 0;
        func_06036d28(e, 3);
        if (D_060b0a0c[S16(e, 38)] == D_060b0a0c[S16(e, 38) + 1] - 1)
            func_0602a664(e, D_060c2620);
        break;
    case 4:
        if (S16(e, 24))
            break;
        S16(e, 24) = 1;
        S16(e, 38)++;
        S16(e, 36) = 0;
        func_06036d28(e, 1);
        func_0602a664(e, D_060b1540);
        break;
    case 12:
        break;
    case 0:
        r = step(e);
        switch (S16(e, 24)) {
        case 1:
            if (r & 0x4000) {
                func_06036d28(e, 2);
                func_060375b0(12, S16(e, 40), 0);
            }
            break;
        case 2:
            break;
        case 3:
            if (r & 0x4000) {
                S16(e, 24) = 0;
                S16(e, 38)--;
                S16(e, 36) = 0;
                func_06036d28(e, 0);
            }
            break;
        }
        break;
    }
}
