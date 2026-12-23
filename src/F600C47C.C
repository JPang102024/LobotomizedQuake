typedef struct { char pad[8]; char c8, c9, c10, c11, c12, c13, c14, c15; } scl_t;
extern char D_0605beea[];
extern void func_0603fc5c(), func_06040248(), func_06040280(), func_0604073c(), func_06040950(), func_060409a8();

/* set up the background screens */
void func_0600c47c(void)
{
    scl_t s;

    func_0603fc5c(1);
    func_06040248(&s);
    s.c8 = 1;
    s.c9 = 1;
    s.c10 = 3;
    s.c11 = 2;
    s.c14 = 1;
    func_06040280(&s);
    func_0604073c(0xff00, 7);
    func_0604073c(4, 6);
    func_0604073c(2, 7);
    func_0604073c(256, 4);
    func_06040950(1, 1, 1);
    func_060409a8(D_0605beea);
}
