extern volatile unsigned short D_06074856;
extern int D_0605bc28;
extern char *D_06064188[], *D_06074c68;
extern char *func_0602d05c();
extern void func_06013248(), func_0603ddc8(), func_0604bef4(), func_06034b44(), func_06035514(), func_060121a4();
extern void func_06035cb8(), func_0604bfc4(), func_0603de80();

/* let the player choose a level */
void func_06011168(void)
{
    int old = 0;
    char title[] = "CHOOSE LEVEL";
    char *name[35];
    int ok[35];
    char a[64], b[64];
    int w, i, font;

    func_06013248(1);
    func_0603ddc8(1);
    func_0604bef4(0x8000, 0, 0, 319, 239);
    w = func_0601259c(2, title);
    for (i = 0; i < 35; i++) {
        name[i] = func_0602d05c(i) + 1;
        ok[i] = 1;
    }
    while (1) {
        if (!(D_06074856 & 0x1000) && (old & 0x1000))
            {
            int k = D_0605bc28;

            if (k > 0)
                k--;
            else
                k = 32;
            D_0605bc28 = k;
        }
        if (!(D_06074856 & 0x2000) && (old & 0x2000)) {
            if (D_0605bc28 < 32)
                D_0605bc28++;
            else
                D_0605bc28 = 0;
        }
        if (!(D_06074856 & 0x800) && (old & 0x800) && ok[D_0605bc28]) {
            D_06074c68 = D_06064188[D_0605bc28];
            return;
        }
        old = D_06074856;
        if (ok[D_0605bc28]) {
            func_06043f2c(a, name[D_0605bc28]);
            func_06043fd4(b, "\"%s\"", D_06064188[D_0605bc28]);
            font = 1;
        } else {
            func_06043fd4(a, "< %s >", name[D_0605bc28]);
            func_06043fd4(b, "< \"%s\" >", D_06064188[D_0605bc28]);
            font = 2;
        }
        func_06034b44();
        func_06035514(160, 120);
        func_060121a4(-(w / 2), -50, 2, title);
        func_060121a4(-func_0601259c(font, a) / 2, 0, font, a);
        func_060121a4(-func_0601259c(font, b) / 2, 16, font, b);
        func_06035cb8();
        func_0604bfc4();
        func_0603de80();
    }
}
