extern char D_06065f74[][256];
extern short D_06065974[][256];
extern void func_06034b9c();

/* draw one letter */
void func_060124e4(int x, int y, int font, unsigned char c)
{
    short p[2];

    p[0] = x;
    p[1] = y;
    if (D_06065f74[font][c])
        func_06034b9c(0, 0x88, (short)font, D_06065974[font][c], p, 0);
}
