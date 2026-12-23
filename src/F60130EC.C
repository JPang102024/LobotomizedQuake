/* previous set bit of mask below bit 'from', or -1 */
int func_060130ec(unsigned int mask, int from)
{
    mask <<= 32 - from;
    from--;
    while (mask) {
        if (mask & 0x80000000)
            return from;
        mask <<= 1;
        from--;
    }
    return -1;
}
