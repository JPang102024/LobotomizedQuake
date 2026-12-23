extern char D_060648c4;
extern int D_060648c0, D_060648c8, D_060648cc, D_060648d0, D_060648d4;

/* walking: start or stop the swing of the weapon */
void func_0603250c(int on)
{
    if (D_060648c4)
        return;
    if (on) {
        if (D_060648c0 == 0) {
            D_060648c0 = 1;
            D_060648c8 = D_060648cc = 0;
            D_060648d0 = 90;
            D_060648d4 = 0;
        }
    } else
        D_060648c0 = on;
}
