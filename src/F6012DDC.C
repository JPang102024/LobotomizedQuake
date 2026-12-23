static __inline__ int FMUL(int a, int b)
{
    int r;

    __asm__ volatile ("dmuls.l %1,%2\n\tsts mach,r11\n\tsts macl,%0\n\txtrct r11,%0" : "=r" (r) : "r" (a), "r" (b) : "r11", "mach", "macl");
    return r;
}

/* derivative of the cubic Hermite curve at t */
int func_06012ddc(int t, int p0, int p1, int m0, int m1)
{
    int t2 = FMUL(t, t);

    return FMUL(6 * t2 - 6 * t, p0) + FMUL(-6 * t2 + 6 * t, p1)
         + FMUL(3 * t2 - 4 * t + 0x10000, m0) + FMUL(3 * t2 - 2 * t, m1);
}
