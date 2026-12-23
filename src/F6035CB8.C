#include "VDPCMD.H"
extern int D_0606e9f4, D_0606e9f8, D_0606e9e8, D_0606b7d8, D_0606b7b8, D_0606b7c0[2];
extern struct {
    short c[4];
} D_0606ea00[];
#define VRAM16(a) (*(volatile short *)(0x25c00000 + (a)))

static __inline__ void gour_flush(void)
{
    if (D_0606e9f4 + D_0606e9f8 > D_0606e9e8)
        D_0606e9f4 = D_0606e9e8 - D_0606e9f8;
    func_06034704(D_0606ea00, D_0606b7d8 + 0x25c00000, D_0606e9f4 << 3);
    D_0606b7d8 += D_0606e9f4 << 3;
    D_0606e9f8 += D_0606e9f4;
    D_0606e9f4 = 0;
}

/* finish the frame's drawing list and point the hardware at it */
void func_06035cb8(void)
{
    short *p;

    if (D_0606e9ec > 0)
        cmd_flush();
    if (D_0606e9f4 > 0)
        gour_flush();
    p = (short *)0x25c00000;
    p[1] = D_0606b7c0[D_0606b7b8] >> 3;
    if (D_0606b7d4 == D_0606b7c0[D_0606b7b8]) {
        short *p = (short *)(0x25c00000 + D_0606b7d4);
        p[0] |= 0x5000;
        p[1] = 4;
    } else {
        short *q = (short *)(D_0606b7d4 - 32 + 0x25c00000);
        q[0] |= 0x1000;
        q[1] = 4;
    }
}
