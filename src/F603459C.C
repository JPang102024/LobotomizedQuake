typedef struct { int a, b, c; } dma_t;
extern void (*D_06000344)();
extern volatile int D_0606b7ac;
extern dma_t D_060c3d30[16];

/* queue a transfer with the VBLANK-IN interrupt masked */
void func_0603459c(int a, int b, int c)
{
    D_06000344(-1, 0x2800);
    D_060c3d30[D_0606b7ac].a = a;
    D_060c3d30[D_0606b7ac].b = b;
    D_060c3d30[D_0606b7ac].c = c;
    D_0606b7ac = (D_0606b7ac + 1) & 15;
    D_06000344(-0x2801, 0);
}
