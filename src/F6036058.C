extern int D_06064944, D_06064948, D_06057398;
extern struct { unsigned short r[20], c[16]; } D_060ce3e0;
extern void func_0603f690(), func_0603f96c(), func_0603f6c4(), func_06042700(), func_06042744(), func_06042788(), func_0603f6ac();
extern int func_06013018();

/* place the sky plane for the view angles */
void func_06036058(int yaw, int pitch)
{
    int s = D_06064944;
    int i;

    for (i = 0; i < 16; i++)
        D_060ce3e0.c[i] = (s & 63) << 8 | (s & 63);
    D_060ce3e0.r[11] = 1;
    if (D_06064948)
        s = 0;
    D_06057398 = -(pitch / 19136) - 65;
    D_060ce3e0.r[8] |= 0x4000;
    func_0603f690(1);
    func_0603f96c(0x11170, 0x11170);
    func_0603f6c4(-(s & 127) << 15, -(s & 127) << 15, -70 << 16);
    func_06042700(160, 120, 150);
    func_06042744(160, 120, 200);
    func_06042788(func_06013018(0x5a0000 - pitch), yaw, 0, 1);
    func_0603f6ac();
}
