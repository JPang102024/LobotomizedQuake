typedef struct { char c0, p1[3], c4, c5, c6, c7; int f8, f12; short s8, s10; int pad[30]; } scl_t;
extern void func_0601601c(), func_060409d0(), func_06040a2c(), func_06016de0();

/* load a 256 KB picture from file f into video memory and show it on a background screen */
void func_0600c510(int f)
{
    scl_t s;

    func_0601601c(f, 0x25e40000, 0x40000);
    func_060409d0(&s);
    s.c0 = 1;
    s.c4 = 1;
    s.c5 = 1;
    s.c6 = 1;
    s.c7 = 0;
    s.f12 = 0x40000;
    *(short *)((char *)&s + 10) = 0;
    func_06040a2c(4, &s);
    func_06016de0();
}
