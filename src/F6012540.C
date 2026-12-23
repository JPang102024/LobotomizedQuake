/* 0x06012540 -- if a tile is present in [page][cell], draw it at (x, y) */
extern char D_06065f74[][256];    /* tile present flags */
extern short D_06065974[][256];   /* tile index */
extern void func_06034b9c(int, int, short, short, short *, int);

/* draw one letter as a dark shadow */
void func_06012540(short x, short y, int page, unsigned char cell)
{
    short pos[2];

    pos[0] = x;
    pos[1] = y;
    if (D_06065f74[page][cell])
        func_06034b9c(0, 137, page, D_06065974[page][cell], pos, 0);
}
