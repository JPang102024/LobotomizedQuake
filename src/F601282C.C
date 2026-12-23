/* the angle of the line (x, y), in degrees * 65536 */
int func_0601282c(int x, int y)
{
    while (x < -0x10000 || x > 0x10000) {
        x >>= 1;
        y >>= 1;
    }
    while (y < -0x10000 || y > 0x10000) {
        x >>= 1;
        y >>= 1;
    }
    return func_0604b950(y, x);
}
