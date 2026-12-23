/* MERGE: F6012D68 */
static __inline__ int FMUL(int a, int b)
{
    int r;

    __asm__ volatile ("dmuls.l %1,%2\n\tsts mach,r11\n\tsts macl,%0\n\txtrct r11,%0" : "=r" (r) : "r" (a), "r" (b) : "r11", "mach", "macl");
    return r;
}

/* a * b in 16.16 */
int func_06012d58(int a, int b)
{
    return FMUL(a, b);
}

/* cubic Hermite interpolation: t in 16.16, end points p0 p1, tangents m0 m1 */
int func_06012d68(int t, int p0, int p1, int m0, int m1)
{
    int t2 = FMUL(t, t);
    int t3 = FMUL(t2, t);
    return FMUL(2 * t3 - 3 * t2 + 0x10000, p0) + FMUL(3 * t2 - 2 * t3, p1)
         + FMUL(t3 - 2 * t2 + t, m0) + FMUL(t3 - t2, m1);
}
