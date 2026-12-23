extern int D_0605be10[], D_06074bd0;
extern char D_06074ab0[];
extern short D_060b0a40;
extern void func_0601df28();

/* show the text of sign n, unless it is already there */
void func_0600a3d4(int n)
{
    if (func_06043f64(D_06074ab0, D_0605be10[n]) || D_06074bd0 <= 0) {
        func_0601df28(0, D_060b0a40 + 23);
        if (D_0605be10[n]) {
            func_06043f2c(D_06074ab0, D_0605be10[n]);
            D_06074bd0 = 240;
        }
    }
}
