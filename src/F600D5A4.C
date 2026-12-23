/* which weapon does pick-up k give? 7 = any other */
int func_0600d5a4(int k)
{
    if (k == 7) return 1;
    if (k == 6) return 2;
    if (k == 4) return 3;
    if (k == 5) return 4;
    if (k == 2) return 5;
    if (k == 3) return 6;
    return 7;
}
