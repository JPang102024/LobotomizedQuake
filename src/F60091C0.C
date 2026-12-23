extern char D_06074ab0[];
extern int D_06074bd0;

/* show message n for 240 screen refreshes (4 seconds) */
void func_060091c0(int n)
{
    if (n) {
        func_06043f2c(D_06074ab0, n);
        D_06074bd0 = 0xf0;
    }
}
