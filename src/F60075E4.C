extern int D_06074888, D_060745c4, D_060745c0;
extern volatile int D_06074894;
extern char D_060745d0[];
extern void (*D_06000344)();
extern void func_060075d4(), D_06007290(), func_06007488(), func_06007588(), func_0604b6d0();

/* hook the refresh routines above to their interrupts, and start reading the pads */
void func_060075e4(void)
{
    D_06074888 = 0;
    D_060745c4 = 0;
    D_060745c0 = 0;
    D_06000344(-1, 3);
    func_0604b6d0(65, func_060075d4);
    D_06000344(-3, 0);
    D_06074894 = 1;
    while (D_06074894)
        ;
    func_0604a4a4(2, 6, 15, D_060745d0, 0);
    D_06000344(-1, 7);
    func_0604b6d0(66, D_06007290);
    func_0604b6d0(64, func_06007488);
    func_0604b6d0(65, func_06007588);
    D_06000344(-8, 0);
}
