/* is there a file of this name? A "+" in front does not count */
int func_06011108(char *name)
{
    int f;

    if (*name == '+')
        name++;
    f = func_060440ec(name, "rb");
    func_0604410c(f);
    return f != 0;
}
