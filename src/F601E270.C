/* copy each of the 32 voices' pending value (if any) into SCSP slot register 6 */
typedef struct { int a, b; short v; short pad; } voice_t;   /* 12 bytes */
typedef struct { short r[16]; } slot_t;                    /* SCSP slot, 32 bytes */
extern voice_t D_060b10e0[32];

/* give all voices their strength back after a pause */
void func_0601e270(void)
{
    int i;

    for (i = 0; i < 32; i++)
        if (D_060b10e0[i].v != -1)
            ((slot_t *)0x05b00000)[i].r[6] = D_060b10e0[i].v;
}
