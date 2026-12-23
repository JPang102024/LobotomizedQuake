/* copy an even number of bytes */
void func_0603fc3c(short *dst, short *src, unsigned int bytes)
{
    unsigned int i;

    if (dst && src) {
        bytes >>= 1;
        for (i = 0; i < bytes; i++)
            *dst++ = *src++;
    }
}
