#include "PAD.H"
typedef struct { short x0, x1, y0, y1; int z; short s12, flags, s16; short pad[21]; } view_t;    /* 60 bytes */
typedef struct { int xy[4]; unsigned short shade[4]; short pic, flags; } spr_t;          /* 28 bytes */
typedef struct { short a[20]; } wall_t;                                         /* 40 bytes */
extern volatile int D_060a178c;
extern int D_06085770, D_060a1134;
extern view_t *D_060a0190[];
extern spr_t *D_06063d80;
extern wall_t *D_0607459c;
extern short func_06016c40();
extern int func_06035e30();
extern void func_060355c0(), func_06019130(), func_06035e78(), func_06034d54();
#define CCR (*(volatile char *)0xfffffe92)

static __inline__ void window(short *p, int n)
{
    p[0] = D_060a0190[n]->x0 + 160;
    p[1] = D_060a0190[n]->y0 + 120;
    p[2] = D_060a0190[n]->x1 + 160;
    p[3] = D_060a0190[n]->y1 + 120;
    func_060355c0(p);
}

/* send the frame's sorted sprites to the drawing list, changing window from sector to sector */
void func_0601a7b4(void)
{
    short p[4];
    short cached = -100, last = -100;
    int n, i, t;
    wall_t *w;

    CCR = 16;
    CCR = 1;
    n = D_060a178c;
    if (!D_06085770)
        return;
    window(p, n);
    for (i = 0; i < D_06085770; i++) {
        if (D_06063d80[i].pic >= 0)
            goto sprite;
        switch (D_06063d80[i].pic) {
        case -2:
            w = D_0607459c + D_06063d80[i].shade[0];
            func_06019130(w, D_060a1134, D_060a0190[n]);
            break;
        case -1:
            D_060a178c--;
            if (D_060a0190[n]->s16)
                func_06035e78(func_06035e30() - 1, 0x2000, D_060a0190[n]->s16);
            n--;
            if (n >= 0)
                window(p, n);
            break;
        default:
        sprite:
            if (D_06063d80[i].pic != last) {
                last = D_06063d80[i].pic;
                cached = func_06016c40(D_06063d80[i].pic);
            }
            func_06034d54(&D_06063d80[i], cached);
            break;
        }
    }
}
MORE_FOLLOWS
