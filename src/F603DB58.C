extern int D_060cd400[];
extern char D_06064c90[];
extern int D_06071220, D_06071224, D_06071228, D_06071230, D_06071234, D_06064e14;
extern void (*D_06000344)();
extern void func_0604e61c(), func_0604e678(), func_0604b6d0(), func_0603dd80();

/* the third processor (DSP): load its program for turning models, and hook "it is done" */
void func_0603db58(void)
{
    int freq = (unsigned)D_060cd400 >> 2;

    func_0604e61c(0, D_06064c90, 97);
    func_0604e678(0, &freq, 1);
    D_06071224 = D_06071220 = D_06071228 = 0;
    D_06071230 = D_06071234 = 0;
    D_06064e14 = 0;
    D_06000344(-1, 32);
    func_0604b6d0(69, func_0603dd80);
    D_06000344(-33, 0);
}
