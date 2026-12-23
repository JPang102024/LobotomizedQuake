extern int D_06064e20;
extern volatile int D_06064e28, D_06064e2c;

/* ask for the picture to be shown, and wait until it is */
void func_0603de80(void)
{
    if (D_06064e20) {
        D_06064e28 = 1;
        while (D_06064e28)
            ;
        while (D_06064e2c)
            ;
    }
}
