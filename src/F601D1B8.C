#include "ENT.H"
typedef struct { short x, y, pic; char flags, pad; } part_t;
typedef struct { short x0, y0, x1, y1; } rect_t;
extern int D_06069e0c[][4];
extern int D_06069e8c, D_06069e90, D_06069e94, D_06069e98, D_06069e9c;
extern short *D_060b09fc;
extern v8_t *D_060b0a2c;
extern part_t *D_060b0a08;
typedef struct { unsigned char pri : 1, ratio : 1, off : 1, cyc : 1, line : 1, back : 1, rest : 2; } dirty_t;
extern dirty_t D_060ce5e0;
extern unsigned short D_060ce660[8];
extern void func_0601df28(), func_060355c0(), func_06016d34(), func_06016dbc();
extern void func_06034b9c(short, short, short, short, short *, short *);

/* step the queue of screen animations and draw the current one at (x, y); returns the frame's flags */
int func_0601d1b8(int x, int y, int once, int draw)
{
    part_t *o;
    short p[2];
    rect_t clip;
    int done, f, clear, x0, y0, n, k, i, fl, snd, next;

    f = 0;
    k = D_06069e0c[D_06069e90][0];
    if (k < 0) {
        if (D_06069e90 == D_06069e8c) {
            D_06069e94 = 0;
            return 0;
        }
        D_06069e90 = (D_06069e90 + 1) & 7;
        k = D_06069e0c[D_06069e90][0];
        D_06069e94 = 0;
        f = D_060b0a2c[D_060b09fc[k]].b;
    }
    D_06069e98--;
    while (D_06069e98 < 0) {
        D_06069e98 += 2;
        D_06069e94++;
        if (D_06069e94 + D_060b09fc[k] >= D_060b09fc[k + 1]) {
            if (D_06069e90 != D_06069e8c) {
                D_06069e90 = (D_06069e90 + 1) & 7;
                k = D_06069e0c[D_06069e90][0];
                if (k < 0)
                    return f;
                D_06069e94 = 0;
            } else {
                D_06069e94 = 0;
                D_06069e9c = 1;
            }
        }
        if (k >= 0) {
            f |= D_060b0a2c[D_06069e94 + D_060b09fc[k]].b;
            snd = D_060b0a2c[D_06069e94 + D_060b09fc[k]].c;
            if (snd != -1)
                func_0601df28(0, snd);
        }
    }
    if (!draw)
        return f;
    if (k < 0)
        return f;
    x0 = x + D_06069e0c[D_06069e90][2];
    y0 = y + D_06069e0c[D_06069e90][3];
    done = 0;
    clear = 0;
    if (k > 49)
        clear = 0x4000;
    clip.x0 = 0;
    clip.y0 = 0;
    clip.x1 = 320;
    clip.y1 = 210;
    func_060355c0(&clip);
    do {
        n = D_06069e94 + D_060b09fc[k];
        for (i = D_060b0a2c[n].a; i < D_060b0a2c[n + 1].a; i++) {
            o = &D_060b0a08[i];
            if (func_06016854(o->pic) == 2) {
                D_060ce5e0.pri = 1;
                D_060ce660[2] &= 0xfff0;
                func_06016d34(o->pic, o->x + x0, o->y + y0);
                done = 1;
                if (once)
                    break;
            } else {
                p[0] = (short)(o->x - 160) + x0;
                p[1] = (short)(o->y - 120) + y0;
                fl = 0;
                if (o->flags & 1)
                    fl = 16;
                if (o->flags & 2)
                    fl |= 32;
                func_06034b9c(fl, 0x14a0, clear, func_06016c40(o->pic), p, 0);
            }
        }
        next = D_06069e0c[D_06069e90][1];
        if (next == -1)
            break;
        if (k == next)
            break;
        clear = 0x4000;
        k = next;
    } while (!once);
    if (!done)
        func_06016dbc();
    return f;
}
