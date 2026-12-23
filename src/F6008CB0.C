extern int abs(int);
extern int D_0605bdf4[3];

/* set the colour the screen moves towards */
void func_06008cb0(int a, int b, int c)
{
    if (abs(a) <= 255 && abs(b) <= 255 && abs(c) <= 255) {
        D_0605bdf4[0] = a;
        D_0605bdf4[1] = b;
        D_0605bdf4[2] = c;
    }
}
