extern int abs(int);
extern int D_0605bdf4[3];

/* move the vector by (a, b, c) unless a component would leave +/-255 */
void func_06008c68(int a, int b, int c)
{
    int x, y, z;

    x = D_0605bdf4[0] + a;
    if (abs(x) > 255)
        return;
    y = D_0605bdf4[1] + b;
    if (abs(y) > 255)
        return;
    z = D_0605bdf4[2] + c;
    if (abs(z) > 255)
        return;
    D_0605bdf4[0] = x;
    D_0605bdf4[1] = y;
    D_0605bdf4[2] = z;
}
