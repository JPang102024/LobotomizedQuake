typedef struct { int a, b; } cmd_t;
extern char D_06074cb1;

/* pause the music */
void func_0601664c(void)
{
    cmd_t c;

    if (D_06074cb1) {
        c.a = 3;
        func_0604e5b8(&c);
    }
}
