extern int D_0606b4b4, D_0606b4b8, D_0606b708, D_0606b714;
extern int D_0606b4bc[], D_0606b57c[];
extern void func_06012e8c();

/* load the menu pictures, and start an empty page */
void func_0602f914(int f)
{
    func_0603ca18(f, D_0606b4bc, D_0606b57c, 48);
    func_06012e8c();
    D_0606b4b4 = 0;
    D_0606b4b8 = -1;
    D_0606b708 = -1;
    D_0606b714 = func_060125e0(1);
}
