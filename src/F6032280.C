extern volatile short D_060648ac;

/* wait for the next interrupt */
void func_06032280(void)
{
    short s = D_060648ac;
    while (s == D_060648ac)
        ;
}
