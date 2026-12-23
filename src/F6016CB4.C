extern int D_06069244, D_06069248, D_06069234, D_06069238, D_0606923c, D_06069240;
extern void func_0603f690(), func_0603f6c4(), func_0603f6ac(), func_0604131c();

/* move the background screen in front (screen 4) to where it should be, and cut it off there */
void func_06016cb4(void)
{
    func_0603f690(4);
    func_0603f6c4(D_06069244 << 16, D_06069248 << 16, 0);
    func_0603f6ac();
    func_0604131c(0, 0, 4, 0xfffffff, (unsigned short)D_06069234, (unsigned short)D_06069238,
                  (unsigned short)D_0606923c, (unsigned short)D_06069240);
}
