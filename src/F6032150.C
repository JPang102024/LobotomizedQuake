extern short D_0606b728, D_0606b72a, D_060648ae;
extern void (*D_06000300)(), (*D_06000344)();
extern void func_06032240(), func_06032254(), func_06032298(), func_06032280(), func_06032320();
extern void func_060322f8(), func_06032344(), func_060323f4(), func_060323b4(), func_06032438();

/* set up VDP2 and hook the vertical blank interrupts */
void func_06032150(void)
{
    D_0606b728 = *(volatile short *)0x25f80004 & 1 ? 255 : 223;
    D_0606b72a = D_0606b728 + 0x5000;
    D_06000300(64, func_06032240);
    D_06000300(65, func_06032254);
    D_06000344(-4, 0);
    func_06032298();
    for (D_060648ae = 0; D_060648ae <= 3; D_060648ae++) {
        func_06032280();
        func_06032320();
        func_060322f8();
        func_06032344(D_060648ae);
    }
    func_060323f4();
    func_060323b4();
    func_06032438();
    D_06000344(-1, 3);
    D_06000300(64, 0);
    D_06000300(65, 0);
}
