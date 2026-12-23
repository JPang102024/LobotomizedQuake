extern char D_06074aaf;
extern int D_060648d8;

/* next weapon that the player has, back to the axe after the last */
void func_06034508(int bits)
{
    int r = func_060130b4(bits, D_06074aaf);

    if (r == -1)
        r = 0;
    D_06074aaf = r;
    D_060648d8 = 0;
}
