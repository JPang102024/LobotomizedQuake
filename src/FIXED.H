/* 16.16 fixed-point multiply: (a * b) >> 16 using the SH-2 64-bit multiplier.
 * An inline function in the original (a macro allocates registers differently). */
static __inline__ int FIXED_MUL(int a, int b)
{
    int r, h;
    __asm__ volatile ("dmuls.l %2,%3\n\tsts mach,%1\n\tsts macl,%0\n\txtrct %1,%0"
            : "=r" (r), "=r" (h) : "r" (a), "r" (b) : "mach", "macl");
    return r;
}
