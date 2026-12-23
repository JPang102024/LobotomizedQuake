extern unsigned short D_06064e54;
extern int D_06064e50;

/* which background screen the next calls are about, and hold back the changes until func_0603f6ac */
void func_0603f690(int v)
{
    if (D_06064e54 == 1)
        D_06064e54 = 0;
    D_06064e50 = v;
}
