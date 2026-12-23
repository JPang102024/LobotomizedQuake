/* next set bit of mask above bit 'from', or -1 */
int func_060130b4(unsigned int mask, int from)
{
    from++;
    mask >>= from;
    while (mask) {
        if (mask & 1)
            return from;
        mask >>= 1;
        from++;
    }
    return -1;
}
