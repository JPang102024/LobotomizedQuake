extern int D_060c314c, D_060647e4, D_060c3150, D_060c3144, D_060c35e0;
extern volatile int D_06057394;
extern int D_060c3130[5], D_06064794[5];

/* close the menu, and keep the chosen lines in range */
void func_0602d554(void)
{
    int i;

    D_060c314c = 0;
    D_060647e4 = 0;
    D_060c3150 = 0;
    D_060c3144 = D_06057394 + 6;
    D_060c35e0 = D_06057394 + 15;
    for (i = 0; i < 5; i++) {
        if (D_060c3130[i] < 0)
            D_060c3130[i] = 0;
        if (D_060c3130[i] > D_06064794[i])
            D_060c3130[i] = D_06064794[i];
    }
}
