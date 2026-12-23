extern volatile unsigned int D_06057388;   /* frame counter */

/* wait for n screen refreshes */
void func_060132c8(unsigned int n)
{
    unsigned int t = D_06057388 + n + 1;
    while (D_06057388 < t)
        ;
}
