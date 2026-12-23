extern int D_0606b7b4, D_06074cb4;
extern void func_06012e8c(), func_0601601c();

static __inline__ int skill_file(void)
{
    int r = 0;

    switch (D_06074cb4 & 15) {
    case 0: r = 0; break;
    case 3: r = 1; break;
    case 2: r = 2; break;
    case 1: r = 3; break;
    }
    return r;
}

/* load the texts: the file has one block for each language; read up to the right one, which then stays */
void func_060347f8(int f)
{
    int n, i, p;

    D_0606b7b4 = (p = func_06012f6c(0, 0x1c00));
    func_06012e8c();
    for (i = skill_file(); i >= 0; i--) {
        func_0601601c(f, &n, 4);
        func_0601601c(f, D_0606b7b4, n);
    }
}
