#include "PART2.H"

/* the parts of the page go out to the left and the right */
void func_060315b8(void)
{
    int i, y;
    spart_t *p;

    for (i = 0; i < D_0606b4b4; i++) {
        p = &D_060c3270[i];
        p->s12 = p->x >> 16;
        p->s14 = p->y >> 16;
        y = p->s16;
        p->s16 = (i & 1) ? y - 300 : y + 300;
        p->s18 = p->s18;
        p->s20 = 0;
        p->s22 = 0;
        if (D_060c3270[i].type == 0)
            p->s16 = 0;
    }
}
