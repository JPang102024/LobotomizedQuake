#include "ENT.H"
typedef struct { short x, y; } pos_t;
typedef struct { short c[4]; } gour_t;
extern short D_06061b90[];
extern vec_t *func_060125ec();
extern void func_0604c4e4(), func_060179e8(), func_0603caa8();
extern void func_060357c8(int, short, pos_t *, gour_t *);

/* clip a shaded quad to the screen and draw what is left */
void func_06018900(unsigned char *q, int *light, int m, int first, int colour)
{
    vec_t v[48], a[48];
    int l2[48], l[48];
    pos_t p[4];
    gour_t c;
    int n;
    int k;
    int i, j;

    for (i = 0; i < 4; i++) {
        func_060125ec(q[i] + first, &v[i]);
        func_0604c4e4(m, &v[i], &a[i]);
    }
    for (i = 0; i < 4; i++)
        l[i] = light[i] << 16;
    func_060179e8(2, 0x50000, 1, a, l, 1, v, l2, &n);
    for (i = 0; i < n * 4; i++) {
        short xy[2];

        func_0603caa8(&v[i], xy);
        a[i].x = xy[0] << 16;
        a[i].y = xy[1] << 16;
        l[i] = l2[i];
        if (a[i].x > 0x7d00000)
            a[i].x = 0x7d00000;
        if (a[i].x < -0x7d00000)
            a[i].x = -0x7d00000;
        if (a[i].y > 0x7d00000)
            a[i].y = 0x7d00000;
        if (a[i].y < -0x7d00000)
            a[i].y = -0x7d00000;
        a[i].z = 0;
    }
    k = n;
    func_060179e8(0, -160 << 16, 1, a, l, k, v, l2, &n);
    func_060179e8(0, 160 << 16, 0, v, l2, n, a, l, &k);
    func_060179e8(1, -120 << 16, 1, a, l, k, v, l2, &n);
    func_060179e8(1, 120 << 16, 0, v, l2, n, a, l, &k);
    for (i = 0; i < k; i++) {
        for (j = 0; j < 4; j++) {
            p[j].x = a[i * 4 + j].x >> 16;
            p[j].y = a[i * 4 + j].y >> 16;
            c.c[j] = D_06061b90[l[i * 4 + j] >> 16];
        }
        func_060357c8(0x4c4, colour, p, &c);
    }
}
