extern void func_06043f48();
#define REG(a) (*(volatile int *)(a))

/* copy n bytes: SCU DMA when both ends allow it, else the CPU */
void func_06034704(unsigned int src, unsigned int dst, int n)
{
    if (n) {
        while (func_060347a8())
            ;
        if (src < 0x6000000)
            goto cpu;
        if (src > 0x6100000)
            goto cpu;
        if (dst < 0x200000)
            goto dma;
        if (dst > 0x300000)
            goto dma;
    cpu:
        func_06043f48(dst, src, n);
        return;
    dma:

        REG(0x25fe0000) = src;
        REG(0x25fe0004) = dst;
        REG(0x25fe0008) = n;
        REG(0x25fe000c) = 0x101;
        REG(0x25fe0014) = 7;
        REG(0x25fe0010) = 0x100;
        REG(0x25fe0010) = 0x101;
    }
}
