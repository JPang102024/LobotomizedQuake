#include "ENT.H"
typedef struct { unsigned short v[4]; short sect, flags, pad[7], nx, ny, nz; int d; int pad2; } wall_t;   /* 40 bytes */
extern sector_t *D_060745b8;
extern wall_t *D_0607459c;
extern int D_060662d4, D_060662d8, D_06074578;
extern char D_0607f0d0[];
extern int abs(int);
extern vec_t *func_060125ec();

/* note which walls between sectors can be stepped through, and how high the step is */
void func_060157ac(void)
{
    int i, j, a, b;
    vec_t v;

    D_060662d4 = 0x2000;
    D_060662d8 = 0;
    for (i = 0; i < D_06074578; i++) {
        for (j = D_060745b8[i].first; j <= D_060745b8[i].last; j++) {
            D_0607f0d0[j] = 0;
            if (D_0607459c[j].ny)
                continue;
            if (D_0607459c[j].flags & 0x100) {
                if (func_06012730(i, func_060125ec(D_0607459c[j].v[0], &v)) > 0xffff)
                    continue;
                if (func_0601261c(i, func_060125ec(D_0607459c[j].v[3], &v)) > 0xffff)
                    continue;
                if (func_06012730(i, func_060125ec(D_0607459c[j].v[1], &v)) > 0xffff)
                    continue;
                if (func_0601261c(i, func_060125ec(D_0607459c[j].v[2], &v)) > 0xffff)
                    continue;
                D_0607f0d0[j] = 1;
            } else {
                a = abs(func_0601261c(i, func_060125ec(D_0607459c[j].v[3], &v)) - func_0601261c(D_0607459c[j].sect, func_060125ec(D_0607459c[j].v[3], &v)));
                b = abs(func_0601261c(i, func_060125ec(D_0607459c[j].v[2], &v)) - func_0601261c(D_0607459c[j].sect, func_060125ec(D_0607459c[j].v[2], &v)));
                if (b > a)
                    a = b;
                if (a > 0x10000) {
                    D_0607f0d0[j] = 2;
                    if (a <= 0x1fffff)
                        D_0607f0d0[j] = 3;
                }
            }
        }
    }
}

/* does nothing */
void func_060159c4(void)
{
}
