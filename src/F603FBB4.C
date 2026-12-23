extern unsigned short D_06064e54, D_06064e4c, D_06064e4e;
extern int D_060ce540[2], D_060ce3a0[2];
extern void func_0603fc3c(), func_0603faa4(), func_0603fcbc();

/* vertical-blank part of the VDP2 update */
void func_0603fbb4(void)
{
    switch (D_06064e54) {
    case 2:
        func_0603fc3c(D_060ce540[0], D_060ce540[1], D_06064e4c * 4);
        func_0603fc3c(D_060ce3a0[0], D_060ce3a0[1], D_06064e4e * 4);
    case 1:
        func_0603faa4();
        D_06064e54 = 0;
        break;
    case 3: case 4: case 5: case 6: case 7:
        break;
    }
    func_0603fcbc();
}
