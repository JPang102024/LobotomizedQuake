extern unsigned int D_06060b90[1024];

/* fixed-point reciprocal square root, table lookup */
int func_06012d04(int x, int n)
{
    int s = 0, k;
    unsigned int *t;

    if (x < 0)
        return 0;
    while (x & ~0x3ff) {
        x >>= 2;
        s++;
    }
    s = s * 2;
    s = s - n + 8;
    t = D_06060b90 + x;
    s = s / 2;
    s = -s;
    s += 31;
    return *t >> (s - n);
}
