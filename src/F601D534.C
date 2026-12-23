/* SCSP register at 0x05b00400 */
void func_0601d534(int v)
{
    *(volatile short *)0x05b00400 = (v & 15) + 0x200;
}
