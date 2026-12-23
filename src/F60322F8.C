extern int *D_060648b0;

/* clear longs from the current pointer up to the next 0x20000 boundary */
void func_060322f8(void)
{
    int **pp = &D_060648b0;
    int *p = *pp;
    int i;

    for (i = (int)p & 0x1fffc; i <= 0x1fffc; i += 4)
        *p++ = 0;
    *pp = p;
}
