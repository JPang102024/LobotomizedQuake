/* SMPC: SF at 0x20100063, COMREG at 0x2010001f */
void func_06012fe8(void)
{
    volatile unsigned char *sf = (volatile unsigned char *)0x20100063;
    volatile unsigned char *com = (volatile unsigned char *)0x2010001f;

    while (*sf & 1)
        ;
    *sf = 1;
    *com = 0x19;
    while (*sf & 1)
        ;
}
