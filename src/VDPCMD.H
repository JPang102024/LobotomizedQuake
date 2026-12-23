/* VDP1 command buffer: 256 commands of 32 bytes, flushed to VRAM by DMA */
typedef struct { short r[16]; } cmd_t;
extern int D_0606e9ec;          /* commands in the buffer */
extern int D_0606e9f0;          /* commands already in VRAM */
extern int D_0606e9e4;          /* most commands per frame */
extern int D_0606b7d4;          /* next VRAM offset */
extern cmd_t D_0606f200[256];
extern void func_06034704();

static __inline__ void cmd_flush(void)
{
    if (D_0606e9ec + D_0606e9f0 > D_0606e9e4)
        D_0606e9ec = D_0606e9e4 - D_0606e9f0;
    func_06034704(D_0606f200, D_0606b7d4 + 0x25c00000, D_0606e9ec << 5);
    D_0606b7d4 += D_0606e9ec << 5;
    D_0606e9f0 += D_0606e9ec;
    D_0606e9ec = 0;
}

static __inline__ cmd_t *cmd_alloc(void)
{
    if (D_0606e9ec == 256)
        cmd_flush();
    return &D_0606f200[D_0606e9ec++];
}
