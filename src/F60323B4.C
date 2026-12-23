/* stop SH-2 on-chip DMA channels 0 and 1 and clear DMAOR */
void func_060323b4(void)
{
    int i, x, off = 0;

    for (i = 0; i < 2; i++) {
        *(volatile int *)(off + 0xffffff80) = 0;    /* SAR */
        *(volatile int *)(off + 0xffffff84) = 0;    /* DAR */
        *(volatile int *)(off + 0xffffff88) = 1;    /* TCR */
        x = *(volatile int *)(off + 0xffffff8c);    /* CHCR */
        *(volatile int *)(off + 0xffffff8c) = 0;
        ((volatile char *)0xfffffe71)[i] = 0;       /* DRCR */
        off = 0x10;
    }
    x = *(volatile int *)0xffffffb0;                /* DMAOR */
    *(volatile int *)0xffffffb0 = 0;
    *(volatile int *)0xffffffb8 = 0;
}
