/* big-endian reads from the level's object parameter stream */
extern char *D_06074594;
extern int D_0606a490;

static __inline__ short read16(void)
{
    int hi, lo;

    hi = D_06074594[D_0606a490] << 8;
    lo = (unsigned char)D_06074594[D_0606a490 + 1];
    D_0606a490 += 2;
    return hi | lo;
}
