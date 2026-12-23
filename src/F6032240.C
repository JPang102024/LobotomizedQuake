extern volatile short D_060648ac;
extern short D_0606b72a;

/* count the interrupts, for the function below */
void func_06032240(void)
{
    ++D_060648ac;
}

/* VDP1: TVMR=0, FBCR=0, PTMR=2, EWDR=0, EWLR=0, EWRR=D_0606b72a */
void func_06032254(void)
{
    short *r = (short *)0x25d00000;

    *r = 0;
    *++r = 0;
    *++r = 2;
    *++r = 0;
    *++r = 0;
    *++r = D_0606b72a;
}
