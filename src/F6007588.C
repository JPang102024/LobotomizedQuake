extern volatile int D_0605739c, D_06057388, D_06057394;
extern void func_0603dfe4(), func_060072e8();

/* end of the screen refresh: count it, change picture, and read the pads */
void func_06007588(void)
{
    D_0605739c = 1;
    func_0603dfe4();
    *(volatile short *)0x25f8010c = 0;
    D_06057388++;
    D_06057394++;
    func_060072e8();
}
