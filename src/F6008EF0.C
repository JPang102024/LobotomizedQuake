/* 0x06008ef0 -- store a vector if every component is within +/-255 */
extern int abs(int);
extern int D_0605bddc[3];

/* set the colour of the screen at once; returns 0 if it is out of range */
int func_06008ef0(int a, int b, int c)
{
    if (abs(a) <= 255 && abs(b) <= 255 && abs(c) <= 255) {
        D_0605bddc[0] = a;
        D_0605bddc[1] = b;
        D_0605bddc[2] = c;
        return 1;
    }
    return 0;
}
