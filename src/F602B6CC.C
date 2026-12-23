typedef struct {
    char pad[84];
} s84_t;
extern s84_t D_06074cc0[];
extern int func_0602b738();

/* hurt the monsters that a shotgun has hit, each once with all its pellets together */
int func_0602b6cc(int a, int b, int *which, int *arg, int n)
{
    int i, c;
    c = 0;
    for (i = 0; i < n; i++, c++) {
        if (which[i] == -1)
            return c;
        func_0602b738(&D_06074cc0[which[i]], a, arg[i], b);
    }
    return c;
}
