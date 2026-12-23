extern int D_06066278[2][8], D_060662b8[2], D_060662c0[2];

/* allocate size bytes from one of two ring buffers, starting with ring start */
int func_06012ee8(int start, int size)
{
    int i = start, p;

    size = (size + 3) & ~3;
    do {
        if (D_060662c0[i] - D_06066278[i][D_060662b8[i]] > size) {
            p = D_06066278[i][D_060662b8[i]];
            D_060662b8[i] = (D_060662b8[i] + 1) & 7;
            D_06066278[i][D_060662b8[i]] = p + size;
            return p;
        }
        i++;
        if (i > 1)
            i = 0;
    } while (i != start);
    return 0;
}
