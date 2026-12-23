extern int D_06074578;
extern void func_060364c0();

/* give all sectors the same light */
void func_0603cddc(int val)
{
    int i;

    for (i = 0; i < D_06074578; i++)
        func_060364c0(i, val);
}
