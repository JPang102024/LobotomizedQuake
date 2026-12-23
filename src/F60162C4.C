extern int D_060813f8, D_06081404, D_060813fc, D_06081400;
extern volatile unsigned int D_06057388;

/* start the loading bar */
void func_060162c4(void)
{
    D_060813f8 = 1;
    D_06081404 = 0;
    D_060813fc = 1;
    D_06081400 = D_06057388;
}
