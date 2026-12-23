#define HI(x) ((x) >> 16)

/* unit vector from a to b; returns the distance */
int func_0602b5c8(int *a, int *b, int *out)
{
    int dx = b[0] - a[0];
    int dy = b[1] - a[1];
    int dz = b[2] - a[2];
    int len = func_06012d04(HI(dx) * HI(dx) + HI(dy) * HI(dy) + HI(dz) * HI(dz), 0) << 16;

    if (len) {
        dx = func_0604c5c4(dx, len);
        dy = func_0604c5c4(dy, len);
        dz = func_0604c5c4(dz, len);
        out[0] = dx < -0x10000 ? -0x10000 : dx > 0x10000 ? 0x10000 : dx;
        out[1] = dy < -0x10000 ? -0x10000 : dy > 0x10000 ? 0x10000 : dy;
        out[2] = dz < -0x10000 ? -0x10000 : dz > 0x10000 ? 0x10000 : dz;
    }
    return len;
}
