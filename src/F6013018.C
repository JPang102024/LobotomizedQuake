/* wrap a 16.16 angle into -180..180 degrees */
int func_06013018(int a)
{
    while (a > 0xb40000)
        a += -0x1680000;
    while (a < -0xb40000)
        a += 0x1680000;
    return a;
}
