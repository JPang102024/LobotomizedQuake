extern char D_06074aaf;
extern int D_060648d8;

/* previous weapon that the player has */
void func_06034534(int bits)
{
    int r = func_060130ec(bits, D_06074aaf);

    if (r == -1)
        r = func_060130ec(bits, 8);
    D_06074aaf = r;
    D_060648d8 = 0;
}
