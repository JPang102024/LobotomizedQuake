#include "VDPCMD.H"
extern int D_0606b7b8, D_0606b7d8, D_0606b7c0[2], D_0606b7c8[2], D_0606e9f8, D_0606e9f4;
extern void func_060357c8(int, short, short *, int);
extern void func_06035cb8(), func_0604bfc4(), func_0603de80();

static __inline__ void flip(void)
{
    D_0606b7b8 = !D_0606b7b8;
    D_0606b7d4 = D_0606b7c0[D_0606b7b8];
    D_0606b7d8 = D_0606b7c8[D_0606b7b8];
    D_0606e9f0 = 0;
    D_0606e9f8 = 0;
    D_0606e9ec = 0;
    D_0606e9f4 = 0;
}

static __inline__ void origin(int x, int y)
{
    cmd_t *c = cmd_alloc();

    c->r[0] = 10;
    c->r[6] = x;
    c->r[7] = y;
}

/* clear both frame buffers to black */
void func_06035ed4(void)
{
    short p[8];

    p[0] = -160;
    p[1] = -120;
    p[2] = 160;
    p[3] = -120;
    p[4] = 160;
    p[5] = 120;
    p[6] = -160;
    p[7] = 120;
    flip();
    origin(160, 120);
    func_060357c8(232, 0x8000, p, 0);
    func_06035cb8();
    func_0604bfc4();
    func_0603de80();
    flip();
    origin(160, 120);
    func_060357c8(232, 0x8000, p, 0);
    func_06035cb8();
    func_0604bfc4();
    func_0603de80();
}
