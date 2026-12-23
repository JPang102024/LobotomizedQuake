typedef struct { int a; short b, c; } q_t;
extern int D_06071224, D_06064e14;
extern q_t D_060c7200[64];
extern void func_0603d930();

/* the DSP is done with one model: start the next */
void func_0603dd80(void)
{
    int s = *(volatile int *)0x25fe0080;

    D_060c7200[D_06071224].c = 2;
    D_06071224 = (D_06071224 + 1) & 63;
    D_06064e14 = 0;
    func_0603d930();
}
