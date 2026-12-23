extern void (*D_06000310)();

/* restart the slave SH-2 at 'entry' */
void func_0601a9c4(void (*entry)())
{
    volatile char *sf = (volatile char *)0x20100063;
    volatile char *com = (volatile char *)0x2010001f;

    *(volatile char *)0xfffffe10 = 1;
    while (*sf & 1)
        ;
    *sf = 1;
    *com = 3;
    while (*sf & 1)
        ;
    D_06000310(0x94, entry);
    *sf = 1;
    *com = 2;
    while (*sf & 1)
        ;
}
