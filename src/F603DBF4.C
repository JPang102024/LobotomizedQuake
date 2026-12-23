typedef struct { int a; short b, c; } q_t;
extern int D_06071220, D_06064e14;
extern q_t D_060c7200[64];
extern void func_0603d930();

/* let the DSP work on model a; there is a queue of 64 */
void func_0603dbf4(int a)
{
    D_060c7200[D_06071220].a = a;
    D_060c7200[D_06071220].b = 0;
    D_060c7200[D_06071220].c = 0;
    D_06071220 = (D_06071220 + 1) & 63;
    if (D_06064e14 == 0)
        func_0603d930();
}
