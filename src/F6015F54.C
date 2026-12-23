extern int D_06068150[], D_06068154, D_06068158;

/* open data file 'name' and set up streaming; returns the buffer size */
int func_06015f54(char *name)
{
    int id;

    if (*name == '+')
        name++;
    id = func_0604c860(name);
    D_06068154 = (int)&D_06068150[1];
    D_06068158 = func_0604ca24(id);
    func_0604d50c(D_06068158, 10);
    func_0604d43c(D_06068158, 3);
    func_0604d0cc(D_06068158, 0xfa000);
    return 8000;
}
