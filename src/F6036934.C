extern short func_0601312c();

/* a random number of so many bits */
int func_06036934(int bits)
{
    int r = func_0601312c() << 16;

    bits = 16 - bits;
    return r >> bits;
}
