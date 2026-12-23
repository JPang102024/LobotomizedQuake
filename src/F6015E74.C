extern int D_06068158, D_06067944[3];
extern int D_06068150[];
extern int D_06068154;
extern int D_06066fe4[];
extern int D_060662dc[];
extern volatile unsigned D_06057388;
extern void (*D_0600026c)();
extern void func_0604d694(), func_06015e58();

/* start the CD file system, waiting out disc changes */
void func_06015e74(void)
{
    char stat[12];
    int cmd[2], r;
    unsigned t;
    int k;

    D_06068158 = 0;
    D_06068154 = 0x6068154;
    D_06067944[0] = 1;
    D_06067944[1] = 100;
    D_06067944[2] = (int)D_06066fe4;
    for (;;) {
        r = func_0604c668(1, D_060662dc, D_06067944);
        k = 3;
        if (r >= 0)
            break;
        D_0600026c();
        if (r == -1 || r == -25) {
            cmd[0] = k;
            func_0604e5b8(cmd);
            D_0600026c();
            t = D_06057388;
            while (D_06057388 - t < 120) {
                if (func_0604e1b4(stat) != -8) {
                    D_0600026c();
                    if ((stat[0] & 15) == 1)
                        goto next;
                }
            }
        }
        D_0600026c();
    next:;
    }
    func_0604d694(func_06015e58, 0);
}
