typedef struct { short r[16]; } cmd_t;
extern void func_06035260();

/* draw a picture of w * 8 by h dots from video memory */
void func_0602f65c(int x, int y, int w, int h, int addr, int colr)
{
    cmd_t c;

    c.r[0] = 0;
    c.r[1] = 0;
    c.r[2] = colr;
    c.r[3] = 0;
    c.r[4] = addr >> 3;
    c.r[5] = (w * 32) | h;
    c.r[6] = x;
    c.r[7] = y;
    c.r[8] = 0;
    c.r[9] = 0;
    c.r[10] = 0;
    c.r[11] = 0;
    c.r[12] = 0;
    c.r[13] = 0;
    c.r[14] = 0;
    c.r[15] = 0;
    func_06035260(&c);
}
