/* sound CPU control: 0 = stop, 1 = load a stub 68000 program, 2 = start */
static __inline__ void fill(int *p, int v, int n)
{
    int i;

    for (i = 0; i < n; i += 4)
        *p++ = v;
}

/* the sound processor: 0 stop it, 1 give it a program that does nothing, 2 start it */
void func_06032344(int mode)
{
    int i;
    int v;
    int n;
    int *p;
    int *base;
    switch (mode) {
    case 0:
        *((volatile char *)0x2010001f) = 7;
        break;
    case 1:
        *((volatile char *)0x25b00400) = 2;
        base = (int *)0x25a00000;
        p = base + 0;
        v = 0x400;
        n = 0x3fc;
        for (i = 0; i <= n; i += 4) {
            *(p++) = v;
        }
        base[0] = 0x7fffc;
        base[0x100] = 0x4e7160fc;
        break;
    case 2:
        *((volatile char *)0x2010001f) = 6;
        break;
    }
}
