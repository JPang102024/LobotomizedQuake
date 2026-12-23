extern void (*D_0600026c)(void);

/* disc error: when the lid is opened, go back to the console's own screen */
void func_06015e58(int a, int err)
{
    if (err == -23)
        D_0600026c();
}
