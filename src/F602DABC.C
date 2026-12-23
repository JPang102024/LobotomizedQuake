extern int D_060647ec, D_060647f0;
extern char D_060c31f0[];

/* ask a yes/no question; 0 takes it away */
void func_0602dabc(char *msg)
{
    if (msg) {
        if (D_060647ec == 0) {
            D_060647ec = 1;
            D_060647f0 = 1;
            func_06043f2c(D_060c31f0, msg);
        }
    } else {
        D_060647ec = 0;
        D_060c31f0[0] = 0;
    }
}
