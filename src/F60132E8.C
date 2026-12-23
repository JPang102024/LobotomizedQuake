#include "PAD.H"
typedef struct body { int pad[11]; struct body *next; int pad2[9]; } body_t;    /* 84 bytes */
typedef struct { unsigned short v[4]; short next, flags, pad[7], nx, ny, nz, pad2[4]; } wall_t;   /* 40 bytes */
typedef struct { short a, b, x, y, z, pad, first, last, pad2[6]; } sector_t;   /* 28 bytes */
typedef struct { int x, y, z; } vec_t;
extern int D_0607e068, D_0607e0c4, D_060745bc, D_06074578;
extern body_t *D_0607e100, D_06074cc0[], *D_0607e120[1000];
extern wall_t *D_0607459c;
extern sector_t *D_060745b8;

/* empty the collision lists, and mark the steep walls that bodies can stand under */
void func_060132e8(void)
{
    int i, j, k, n, d;
    vec_t v;

    D_0607e068 = 0;
    D_0607e0c4 = 0;
    D_0607e100 = D_06074cc0;
    for (i = 0; i < 449; i++)
        D_06074cc0[i].next = &D_06074cc0[i + 1];
    D_06074cc0[i].next = 0;
    for (i = 0; i < 1000; i++)
        D_0607e120[i] = 0;
    for (j = 0; j < D_060745bc; j++)
        if ((D_0607459c[j].ny << 2) > 0xbfff || D_0607459c[j].ny < 0)
            D_0607459c[j].flags |= 0x4000;
    for (n = 0; n < D_06074578; n++) {
        for (j = D_060745b8[n].first; j <= D_060745b8[n].last; j++) {
            if (D_0607459c[j].ny < 0 && (D_0607459c[j].flags & 0x4000) && D_0607459c[j].ny != -0x4000) {
                for (i = 0; i < 4; i++) {
                    func_060125ec(D_0607459c[j].v[i], &v);
                    d = func_0601261c(n, &v);
                    if (abs(d) <= 0xffff)
                        D_0607459c[j].flags &= ~0x4000;
                }
            }
        }
    }
}
MORE_FOLLOWS
