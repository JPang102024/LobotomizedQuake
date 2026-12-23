/* SCU DSP: stop the program and clear program and data RAM */
void func_060323f4(void)
{
    int i;

    *(volatile int *)0x25fe0080 = 0;
    for (i = 0; i < 256; i++)
        *(volatile int *)0x25fe0084 = 0xf0000000;
    for (i = 0; i < 256; i++) {
        *(volatile int *)0x25fe0088 = i;
        *(volatile int *)0x25fe008c = 0;
    }
}
