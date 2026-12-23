extern short *D_060648b4;

/* clear shorts from the current pointer up to the next 0x200 boundary */
void func_06032320(void)
{
    short **pp = &D_060648b4;
    short *p = *pp;
    int i;

    for (i = (int)p & 0x1fe; i <= 0x1fe; i += 2)
        *p++ = 0;
    *pp = p;
}
