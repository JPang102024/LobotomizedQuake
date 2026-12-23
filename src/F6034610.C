typedef struct { int src, dst, n; } dma_t;
extern volatile int D_0606b7b0;
extern int D_0606b7ac;
extern dma_t D_060c3d30[16];
#define REG32(a) (*(volatile int *)(a))
extern void func_06043f48(int, int, unsigned);

static __inline__ void copy(int d, int s, int n)
{
    func_06043f48(d, s, n);
}

/* start the next queued copy: by DMA from high work RAM, by the CPU otherwise */
void func_06034610(void)
{
    if (D_0606b7b0 != D_0606b7ac) {
        if (D_060c3d30[D_0606b7b0].src <= 0x5ffffff || D_060c3d30[D_0606b7b0].src > 0x6100000)
            do { int d = D_060c3d30[D_0606b7b0].dst; int s = D_060c3d30[D_0606b7b0].src; int n = D_060c3d30[D_0606b7b0].n; func_06043f48(d, s, n); } while (0);
        else {
            REG32(0x25fe0000) = D_060c3d30[D_0606b7b0].src;
            REG32(0x25fe0004) = D_060c3d30[D_0606b7b0].dst;
            REG32(0x25fe0008) = D_060c3d30[D_0606b7b0].n;
            REG32(0x25fe000c) = 257;
            REG32(0x25fe0014) = 7;
            REG32(0x25fe0010) = 256;
            REG32(0x25fe0010) = 257;
        }
        D_0606b7b0 = (D_0606b7b0 + 1) & 15;
    }
}
