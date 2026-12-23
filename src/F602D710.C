extern int D_06074ca8, D_06074a40[];

/* may line b of menu page a be chosen now? */
int func_0602d710(int a, int b)
{
    if (a == 4 && b == 2)
        return 0;
    if (a == 0 && b == 2 && D_06074ca8 == 0)
        return 0;
    if (a == 0) {
        if (func_06031a6c() == 0 && b == 1)
            return 0;
        if (func_06031aa0() == 0 && b == 2)
            return 0;
    }
    if (a == 0 && b == 4) {
        if (D_06074ca8 == 0)
            return 0;
        if ((D_06074a40[7] & 1) == 0)
            return 0;
    }
    return 1;
}
