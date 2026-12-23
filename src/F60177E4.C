/* quad q (4 x,y shorts) overlaps rect r (x0,y0,x1,y1)? */
int func_060177e4(short *q, short *r)
{
    if (q[1] < r[2] && q[3] < r[2] && q[5] < r[2] && q[7] < r[2])
        return 0;
    if (q[1] > r[3] && q[3] > r[3] && q[5] > r[3] && q[7] > r[3])
        return 0;
    if (q[0] < r[0] && q[2] < r[0] && q[4] < r[0] && q[6] < r[0])
        return 0;
    if (q[0] > r[1] && q[2] > r[1] && q[4] > r[1] && q[6] > r[1])
        return 0;
    return 1;
}
