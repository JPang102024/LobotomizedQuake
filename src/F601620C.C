/* where track n starts on the disc */
int func_0601620c(int n)
{
    int toc[102];

    func_0604e2f0(toc);
    return toc[n - 1] & 0xffffff;
}
