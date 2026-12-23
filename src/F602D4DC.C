extern unsigned char D_06074a8a;

/* load saved game n; returns what the level loop must do, 0 if there is none */
int func_0602d4dc(int n)
{
    if (func_060317d4(n)) {
        func_06031ab0(n);
        return D_06074a8a;
    }
    return 0;
}
