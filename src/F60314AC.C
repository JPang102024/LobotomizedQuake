#include "PART2.H"

/* the parts of the page come in from the left and the right in turn */
void func_060314ac(void)
{
    int i;
    spart_t *p;

    for (i = 0; i < D_0606b4b4; i++) {
        p = &D_060c3270[i];
        p->s16 = p->x >> 16;
        p->s18 = p->y >> 16;
        p->s12 = p->s16 + ((i & 1) ? -300 : 300);
        p->s14 = p->s18;
        p->s20 = 0;
        p->s22 = 0;
        if (D_060c3270[i].type == 0)
            p->s12 = 0;
    }
}
