typedef struct { short w[16]; } cmd_t;   /* VDP1 command, 32 bytes */
extern unsigned int D_0606b7d4;
extern cmd_t D_0606f200[];
#define VRAM16(a) (*(short *)(0x25c00000 + (a)))

/* change command i: more control bits, and which one comes next */
void func_06035e78(int i, int ctrl, int link)
{
    int j = i - (D_0606b7d4 >> 5);

    if (j >= 0) {
        D_0606f200[j].w[0] = ctrl | D_0606f200[j].w[0];
        D_0606f200[j].w[1] = link << 2;
    } else {
short *p = (short *)(0x25c00000 + (i << 5));
p[0] = ctrl | p[0];
p[1] = link << 2;
    }
}
