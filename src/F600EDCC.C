extern unsigned char *D_06074a10[];
extern short *D_06074c90[];
extern void func_060348a8(), func_0603de80();

#define blit(pix, pal)                \
    for (y = 0; y < 240; y++)         \
        for (x = 0; x < 320; x++)     \
            *(short *)(0x25c80000 + (y * 1024 + x * 2)) = pal[pix[y * 320 + x]]

/* show full-screen picture n in both frame buffers */
void func_0600edcc(int n)
{
    int y, x;
    unsigned char *pix = D_06074a10[n];
    short *pal = D_06074c90[n];

    func_060348a8(0, 0);
    blit(pix, pal);
    func_0603de80();
    blit(pix, pal);
    func_0603de80();
}
