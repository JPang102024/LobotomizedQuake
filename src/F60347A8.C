/* SCU interrupt status register */
int func_060347a8(void)
{
    return *(volatile int *)0x25fe007c & 0x120;
}
