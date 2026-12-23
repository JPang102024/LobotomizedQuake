/* 0x0601287c -- squared length of a 16.16 vector (integer parts), via 0x06012d04 */
extern int func_06012d04(int, int);

/* length of (x, y, z) in whole units */
int func_0601287c(int x, int y, int z)
{
    int a = (short)(x >> 16), b = (short)(y >> 16), c = (short)(z >> 16);
    return func_06012d04(a * a + b * b + c * c, 0);
}
