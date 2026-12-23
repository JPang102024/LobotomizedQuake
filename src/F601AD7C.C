#include "ENT.H"
typedef struct { short v[4], next, flags; short pad[14]; } wall_t;              /* 40 bytes */
typedef struct { short x0, x1, y0, y1; int z; char num, left; short flags, time, next[21]; } view_t;    /* 60 bytes */
typedef struct { short a[6], first, last, flags, pad[5]; } sect_t;     /* 28 bytes */
extern sect_t *D_060745b8;
extern wall_t *D_0607459c;
extern view_t D_060a1f90[], *D_060a0190[], *D_060847d0[];
extern info_t *D_06074b74, *D_0607e120[];
extern short D_06069252, D_06069250, D_0606924e, D_0606924c, D_060a0180, D_060847c0, D_06085778, D_060a1138, D_06063d66;
extern int D_06063d7c, D_06069ba0, D_060b09f4, D_06069254, D_060a1788, D_060a1780, D_0605bc28, D_06063d88, D_06063d8c, D_06069b64[];
extern volatile int D_060a178c;
extern int D_06074a40[];
extern void *D_060a1134;
extern vec_t D_06069bac[];
extern char D_0605bc38;
extern void func_0603dbe8(), func_0601a564(), func_0601aa28(), func_0601ab30(), func_0603dbf4(), func_060355c0(), func_06019a48(), func_0601c9f8(), func_0603e33c(), func_06035e78();

/* the one with the fewest sectors still in front of it */
static __inline__ view_t *pick(void)
{
    view_t *v, *best = 0;
    int i;
    int min = 1000;

    for (i = 0; i < D_060a1788; i++) {
        v = D_060a0190[i];
        if (v->left > 0 && v->left < min) {
            min = v->left;
            best = v;
        }
    }
    best->left = 0;
    return best;
}

/* draw everything the player can see */
void func_0601ad7c(void *m)
{
    short r[4];
    view_t *a[1000];
    view_t *v;
    info_t *o;
    int i, n, t, k, fix, done;

    func_0603dbe8();
    D_06063d7c++;
    D_060a0180 = 160;
    D_060847c0 = 120;
    D_06085778 = -160;
    D_060a1138 = -120;
    D_06069252 = 160;
    D_06069250 = 120;
    D_0606924e = -160;
    D_0606924c = -120;
    for (i = 0; i < D_06069ba0; i++)
        func_0604c4e4(m, D_06069b64[i], &D_06069bac[i]);
    D_060a1134 = m;
    D_060b09f4 = 0;
    D_06069254 = 0x7fffffff;
    D_060a1f90[D_06074b74->sect].x0 = -160;
    D_060a1f90[D_06074b74->sect].y0 = -110;
    D_060a1f90[D_06074b74->sect].x1 = 160;
    D_060a1f90[D_06074b74->sect].y1 = D_06063d66;
    D_060a1f90[D_06074b74->sect].flags |= 2;
    D_060a1788 = 1;
    D_060a0190[0] = &D_060a1f90[D_06074b74->sect];
    func_0601a564(D_06074b74->sect, m);
    do {
        done = 1;
        for (i = 0; i < D_060a1788; i++) {
            int k = D_060a0190[i] - D_060a1f90;
            if (D_060a1f90[k].flags & 1) {
                D_060a1f90[k].flags &= ~1;
                func_0601a564(k, m);
                done = 0;
            }
        }
    } while (!done);
    fix = 0;
    for (i = 0; i < D_060a1788; i++) {
        if (D_060745b8[D_060a0190[i] - D_060a1f90].flags & 2)
            fix = 1;
    }
    for (i = 0; i < D_060a1788; i++) {
        D_060a0190[i]->num = 0;
        D_060a0190[i]->left = 0;
    }
    func_0601aa28();
    n = 0;
    for (i = 0; i < D_060a1788; i++) {
        if (!D_060a0190[i]->left)
            a[n++] = D_060a0190[i];
    }
    if (D_0605bc28 == 28 || (D_06074a40[7] & 0x100)) {
        for (i = 0; i < D_060a1788; i++) {
            if (D_0607459c[D_060745b8[D_060a0190[i] - D_060a1f90].last].flags & 64) {
                if (((D_060a0190[i] - D_060a1f90) & 7) == (D_06063d7c & 7))
                    func_0603efc8(D_060a0190[i] - D_060a1f90, D_060745b8[D_060a0190[i] - D_060a1f90].last);
            } else if (D_0607459c[D_060745b8[D_060a0190[i] - D_060a1f90].last - 1].flags & 64) {
                if (((D_060a0190[i] - D_060a1f90) & 7) == (D_06063d7c & 7))
                    func_0603efc8(D_060a0190[i] - D_060a1f90, D_060745b8[D_060a0190[i] - D_060a1f90].last - 1);
            }
        }
    }
    func_0601ab30(a, n, fix);
    D_060a1780 = 0;
    while (D_060a1780 < D_060a1788) {
        int first = 0;

        if (n <= 0) {
            a[n++] = pick();
        }
        D_060847d0[D_060a1780++] = a[first];
        if (D_0605bc38) {
            for (o = D_0607e120[a[first] - D_060a1f90]; o; o = o->next) {
                if ((o->flags & 0x02000080) == 0x02000000)
                    func_0603dbf4(o);
            }
        }
        for (i = first + 1; i < n; i++)
            a[i - 1] = a[i];
        n--;
        for (i = 0; i < D_060847d0[D_060a1780 - 1]->num; i++) {
            v = &D_060a1f90[D_060847d0[D_060a1780 - 1]->next[i]];
            if (--v->left == 0)
                a[n++] = v;
        }
        func_0601ab30(a, n, fix);
    }
    D_060a1788 = D_060a1780;
    for (i = 0; i < D_060a1780; i++) {
        D_060a0190[i] = D_060847d0[D_060a1780 - i - 1];
        D_060a0190[i]->flags = 0;
    }
    k = (D_060a1788 - D_06063d8c) >> 1;
    D_06063d88 += k;
    D_06063d8c = D_060a1788;
    if (D_06063d88 < 0)
        D_06063d88 = 0;
    if (D_06063d88 > D_060a1788 - 1)
        D_06063d88 = D_060a1788 - 1;
    D_060a178c = D_06063d88;
    *(volatile unsigned short *)0x21000000 = 0xffff;
    for (i = D_060a1788 - 1; i > D_060a178c; i--) {
        r[0] = D_060a0190[i]->x0 + 160;
        r[1] = D_060a0190[i]->y0 + 120;
        r[2] = D_060a0190[i]->x1 + 160;
        r[3] = D_060a0190[i]->y1 + 120;
        func_060355c0(r);
        func_06019a48(D_060a0190[i] - D_060a1f90, m, 0);
        func_0601c9f8(D_06074b74, m, D_060a0190[i] - D_060a1f90);
        func_0603e33c(D_060a0190[i] - D_060a1f90, m);
    }
    t = func_06035e30() - 1;
    for (; i >= 0; i--) {
        k = func_06035e30();
        func_0601c9f8(D_06074b74, m, D_060a0190[i] - D_060a1f90);
        func_0603e33c(D_060a0190[i] - D_060a1f90, m);
        if (func_06035e30() != k) {
            func_06035e78(func_06035e30() - 1, 0x3000, 0);
            D_060a0190[i]->time = k;
        } else
            D_060a0190[i]->time = 0;
    }
    func_06035e78(t, 0x1000, func_06035e30());
}
