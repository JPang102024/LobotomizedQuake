extern int D_060813f8;
extern void func_0604ccc4(), func_0604cad8();

/* add the sector count of file 'name' to the total to load */
void func_060162f4(char *name)
{
    int n, f;

    if (*name == '+')
        name++;
    f = func_0604ca24(func_0604c860(name));
    func_0604ccc4(f, 0, &n, 0);
    func_0604cad8(f);
    D_060813f8 += n;
}
