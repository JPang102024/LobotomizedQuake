extern volatile unsigned short D_060ce554[2];
extern int D_060cd6c0[2], D_060ce548[2], D_060ce550, D_06064e5c;
extern short *D_06074424;
extern char D_060cd6d0[], D_060cdd38[], D_060ce3e0[], D_060ce580[], D_060ce440[], D_060ce560[];
extern struct { short a, b, c, d, e, f, g, h[13]; } D_060ce3b0;
extern void func_0603fc3c();

/* copy the VDP2 register images out */
void func_0603faa4(void)
{
    int p, q;

    if (D_060ce554[0] && D_060cd6c0[0]) {
        func_0603fc3c(D_060cd6c0[0], D_060cd6d0, D_060ce548[0] * 2);
        D_060ce554[0] = 0;
    }
    if (D_060ce554[1] && D_060cd6c0[1]) {
        func_0603fc3c(D_060cd6c0[1], D_060cdd38, D_060ce548[1] * 2);
        D_060ce554[1] = 0;
    }
    p = D_060ce550;
    q = p + 128;
    if (p) {
        func_0603fc3c(p, D_06064e5c, 96);
        func_0603fc3c(q, D_06064e5c + 104, 96);
    }
    D_06074424[0] = D_060ce3b0.a;
    D_06074424[1] = D_060ce3b0.b;
    D_06074424[3] = D_060ce3b0.d;
    func_0603fc3c((char *)D_06074424 + 14, D_060ce3b0.h, 26);
    func_0603fc3c((char *)D_06074424 + 40, D_060ce3e0, 72);
    func_0603fc3c((char *)D_06074424 + 112, D_060ce580, 64);
    func_0603fc3c((char *)D_06074424 + 176, D_060ce440, 16);
    func_0603fc3c((char *)D_06074424 + 192, D_060ce560, 32);
}
