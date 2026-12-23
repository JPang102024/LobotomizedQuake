/* print n (0..999) with "%d"; returns the padding width for the missing digits */
int func_06012160(char *s, int n, int w)
{
    int x = 0;

    if (n > 999)
        n = 999;
    if (n <= 99)
        x = w;
    if (n <= 9)
        x += w;
    if (n < 0)
        n = 0;
    func_06043fd4(s, "%d", n);
    return x;
}
