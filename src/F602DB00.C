extern int D_060647ec, D_060647f0;
extern char D_060c31f0[], D_0606b434[];
extern int func_0601259c();
extern void func_0603d618(), func_060121a4();

/* draw the yes/no question box, breaking its text into lines */
void func_0602db08(void)
{
    char c[2];
    char *s;
    int y, n, brk, w, x, x2;

    if (!D_060647ec)
        return;
    c[1] = 0;
    c[0] = 145;
    y = -35;
    func_0603d618(-99, y, c, 0, 64);
    c[0]++;
    y += 8;
    n = 0;
    s = D_060c31f0;
    do {
        brk = 0;
        D_0606b434[n++] = *s;
        D_0606b434[n] = 0;
        if (func_0601259c(2, D_0606b434) > 186) {
            brk = 1;
            while (*s != ' ') {
                s--;
                n--;
            }
            D_0606b434[n] = 0;
        } else if (*s == 10 || *s == 0)
            brk = 1;
        if (brk) {
            func_0603d618(-99, y, c, 0, 64);
            D_0606b434[n - 1] = 0;
            w = -(func_0601259c(2, D_0606b434) >> 1);
            if (w)
                func_060121a4(w, y, 2, D_0606b434);
            y += 8;
            n = 0;
        }
        if (!*s)
            break;
        s++;
    } while (1);
    func_0603d618(-99, y, c, 0, 64);
    y += 8;
    func_0603d618(-99, y, c, 0, 64);
    x = -(func_0601259c(1, "Yes") / 2);
    x -= 20;
    x2 = -(func_0601259c(1, "No") / 2);
    x2 += 20;
    func_060121a4(x, y, D_060647f0 ? 1 : 2, "Yes");
    func_060121a4(x2, y, D_060647f0 ? 2 : 1, "No");
    c[0]++;
    y += 8;
    func_0603d618(-99, y, c, 0, 64);
}
