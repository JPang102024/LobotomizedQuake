extern int D_060647e4, D_060c3130[], D_06064794[], D_06074ca8, D_06074a40[];

static __inline__ int allowed(int item, int v)
{
    if (item == 4 && v == 2)
        return 0;
    if (item == 0 && v == 2 && D_06074ca8 == 0)
        return 0;
    if (item == 0) {
        if (func_06031a6c() == 0 && v == 1)
            return 0;
        if (func_06031aa0() == 0 && v == 2)
            return 0;
    }
    if (item == 0 && v == 4) {
        if (D_06074ca8 == 0)
            return 0;
        if (!(D_06074a40[7] & 1))
            return 0;
    }
    return 1;
}

/* move the current menu item by d, wrapping and skipping disabled values */
int func_0602d7a4(int d)
{
    int again = 1, first = 1;

    while (again) {
        if (D_060c3130[D_060647e4] > D_06064794[D_060647e4])
            D_060c3130[D_060647e4] = 0;
        else if (D_060c3130[D_060647e4] < 0)
            D_060c3130[D_060647e4] = D_06064794[D_060647e4];
        else
            again = 0;
        if (d && first) {
            again = 1;
            D_060c3130[D_060647e4] += d;
            first = 0;
        }
        if (!allowed(D_060647e4, D_060c3130[D_060647e4])) {
            D_060c3130[D_060647e4] += d ? d : 1;
            again = 1;
        }
    }
    return D_060c3130[D_060647e4];
}
