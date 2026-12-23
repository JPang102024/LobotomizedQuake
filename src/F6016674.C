typedef struct { int a, b, c, d; char e, pad[3]; } cmd_t;
extern char D_06074cb1;

/* go on with the music */
void func_06016674(void)
{
    cmd_t c;

    if (D_06074cb1) {
        c.a = 3;
        c.c = 3;
        c.e = -1;
        func_0604e4ec(&c);
    }
}
