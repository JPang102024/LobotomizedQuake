extern void func_0601a708();

/* slave CPU main loop */
void func_0601a978(void)
{
    __asm__ volatile ("stc sr,r0\n\tor #0xf0,r0\n\tldc r0,sr" : : : "r0");
    *(volatile short *)0xfffffee2 = 0;
    *(volatile short *)0xfffffe60 = 0;
    *(volatile char *)0xfffffe10 = 1;
    while (1) {
        while (!(*(volatile char *)0xfffffe11 & 0x80))
            ;
        *(volatile char *)0xfffffe11 = 0;
        func_0601a708();
        *(volatile unsigned short *)0x21800000 = 0xffff;
    }
}
