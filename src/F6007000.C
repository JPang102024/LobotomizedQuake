extern char D_06065660[], D_060cf0f0[];
extern char D_060ffc00[];
extern void func_06053ba4(), func_060117c8();

/* program entry: set the stack, clear BSS, run the game */
void func_06007000(void)
{
    char *p;
    unsigned int i;

    func_06053ba4();
    __asm__ volatile ("mov %0,r15" : : "r" (func_06007000));
    for (p = D_06065660; p < D_060cf0f0; p++)
        *p = 0;
    p = D_060ffc00;
    for (i = 0; i < 1024; i++)
        *p = 0;
    func_060117c8();
}
