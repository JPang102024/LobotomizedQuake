#define SLOT_REG(n, r) (*(volatile short *)(0x05b00000 + (n) * 32 + (r)))
typedef struct { int a, b; short v; short pad; } voice_t;   /* 12 bytes */
typedef struct { int a, f4, c, d; } snd_t;                 /* 16 bytes */
extern int D_06069ea0[32];
extern short D_06069f20[32];
extern snd_t D_060b0a50[];
extern voice_t D_060b10e0[32];

/* remember each active voice's register 6 and mute it */
void func_0601e204(void)
{
    int i;
    short s;
    int slot;

    for (i = 0; i < 32; i++) {
        if (D_06069ea0[i] != -1 && D_060b0a50[D_06069f20[i]].f4 != -1) {
            slot = 0x05b00000 + i * 32;
            s = D_060b10e0[i].v = *(volatile short *)(slot + 12);
            *(volatile short *)(slot + 12) = s | 0xff;
        } else
            D_060b10e0[i].v = -1;
    }
}
