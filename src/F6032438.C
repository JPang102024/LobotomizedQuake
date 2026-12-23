static __inline__ void fill(short *p, short v, int n)
{
    int i;

    for (i = 0; i < n; i += 2)
        *p++ = v;
}

void func_06032438(void)
{
    fill((short *)0x25b00800, 0, 0x400);
}
