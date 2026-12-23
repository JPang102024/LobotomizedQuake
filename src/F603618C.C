extern short D_06071200[16];

/* copy 16 colours into VDP2 colour RAM entries 256..271 */
void func_0603618c(void)
{
    int i, k;

    for (i = 0; i < 16; i++) {
        k = i + 256;
        ((volatile short *)0x25f00000)[k] = D_06071200[i];
    }
}
