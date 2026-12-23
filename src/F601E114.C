typedef struct { int key; short snd, level, reg6; short pad; } voice_t;   /* 12 bytes */
typedef struct { int a, f4, c, d; } snd_t;
extern snd_t D_060b0a50[];
extern voice_t D_060b10e0[32];
extern short D_06069f20[32];
extern int D_06069ea0[32];

/* snapshot every voice's slot state */
void func_0601e114(void)
{
    int i;
    volatile short *slot;

    for (i = 0; i < 32; i++) {
        if (D_060b0a50[D_06069f20[i]].f4 != -1) {
            slot = (volatile short *)(0x05b00000 + i * 32);
            D_060b10e0[i].key = D_06069ea0[i];
            D_060b10e0[i].snd = D_06069f20[i];
            D_060b10e0[i].level = ((unsigned short)slot[11] >> 8) & 31;
            D_060b10e0[i].reg6 = (unsigned char)slot[6];
        } else
            D_060b10e0[i].snd = -1;
    }
}
