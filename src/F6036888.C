/* squared distance between two 16.16 points (integer part times full value) */
int func_06036888(int *a, int *b)
{
    int dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2];

    return (short)(dx >> 16) * dx + (short)(dy >> 16) * dy + (short)(dz >> 16) * dz;
}
