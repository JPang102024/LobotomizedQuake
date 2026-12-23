extern short D_0606b730[48];
extern short D_0606b728;

/* build the 3 VDP1 setup commands (system clip, local coordinates, end) and copy them */
static __inline__ void fill(short *p, short v, int n)
{
    int i;

    for (i = 0; i < n; i += 2)
        *p++ = v;
}

static __inline__ void copy(short *s, short *d, int n)
{
    int i;

    for (i = 0; i < n; i += 2)
        *d++ = *s++;
}

/* an empty drawing list, so the screen stays black while starting */
void func_06032298(void)
{
    short *p = D_0606b730;

    fill(p, 0, 96);
    p[0] = 9;
    p[10] = 0x13f;
    p[11] = D_0606b728;
    p[16] = 10;
    p[32] = 0x8000;
    copy(D_0606b730, (short *)0x25c00000, 96);
}
