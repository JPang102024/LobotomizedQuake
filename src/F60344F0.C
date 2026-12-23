extern char D_06074aaf;

/* choose weapon v (0 to 7); the change takes a moment */
void func_060344f0(int v)
{
    if (v < 0)
        return;
    if (v > 7)
        return;
    D_06074aaf = v;
}
