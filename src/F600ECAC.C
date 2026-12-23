extern char *D_06074c90[], *D_06074a10[];
extern void func_0601601c(), func_06015fc0();

/* load the title pictures */
void func_0600ecf8(void)
{
    char *name[5];
    int i, f, w, h;

    name[0] = "+QUAKER3.PIC";
    name[1] = "+SEGA.PIC";
    name[2] = "+DRKLOGO.PIC";
    name[3] = "+LITLOGO2.PIC";
    name[4] = "+QUAKER2.PIC";
    for (i = 0; i < 5; i++) {
        f = func_06015f54(name[i]);
        D_06074c90[i] = (char *)func_06012f6c(1, 512);
        func_0601601c(f, D_06074c90[i], 512);
        func_0601601c(f, &w, 4);
        func_0601601c(f, &h, 4);
        D_06074a10[i] = (char *)func_06012f6c(1, 320 * 240);
        func_0601601c(f, D_06074a10[i], 320 * 240);
        func_06015fc0(f);
    }
}
