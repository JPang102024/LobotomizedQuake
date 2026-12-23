extern int D_06063d9c;
extern char D_06063d9f;

/* volume of the music, 0 to 7 */
void func_0601d54c(int n)
{
    volatile char *p;
    short v;

    D_06063d9c = (n < 0) ? 0 : n;
    D_06063d9c = (n > 7) ? 7 : n;
    v = D_06063d9f * 32;
    p = (volatile char *)0x05b00217;
    *p = v;
    p = (volatile char *)0x05b00220;
    *p = v;
}
