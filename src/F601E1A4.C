typedef struct { int key; short snd, level, reg6; short pad; } voice_t;   /* 12 bytes */
extern voice_t D_060b10e0[32];
extern void func_0601dd70();

/* restart the voices saved by func_0601e114 */
void func_0601e1a4(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (D_060b10e0[i].snd != -1)
            func_0601dd70(D_060b10e0[i].key, D_060b10e0[i].snd, D_060b10e0[i].reg6, D_060b10e0[i].level);
        else
            D_060b10e0[i].snd = -1;
    }
}
