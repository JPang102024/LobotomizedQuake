typedef struct { short r[16]; } cmd_t;
extern int *D_0606b57c[], D_0606b63c[];
extern void func_06035260();

static __inline__ void sprite(int x, int y, int w, int h, int addr, int mode)
{
    cmd_t c;

    c.r[0] = 0;
    c.r[1] = 0;
    c.r[2] = mode;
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

/* draw menu picture n half see-through */
void func_0602f834(int x, int y, int n)
{
    sprite(x, y, D_0606b57c[n][0], D_0606b57c[n][1], D_0606b63c[n], 171);
}
