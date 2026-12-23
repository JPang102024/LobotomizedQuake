typedef struct { int a, b; } cmd_t;

/* stop the music */
int func_06016270(void)
{
    cmd_t c;

    c.a = 3;
    return func_0604e5b8(&c);
}
