#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
typedef struct { char pad[10]; short flags; char pad2[28]; } edge_t;
extern sector_t *D_060745b8;
extern edge_t *D_0607459c;
extern short D_0607e06c;
extern void func_06013af0();

/* try the walls and floors of sector n (func_06014644 has this built in) */
void func_06013d74(int n, info_t *i)
{
    sector_t *s = &D_060745b8[n];
    int k;
    int j;

    for (j = s->first; j <= s->last; j++) {
        k = j;
        if (!(i->flags & D_0607459c[k].flags & 0x1f00))
            continue;
        if (((unsigned short)D_0607459c[k].flags >> 14) & 1)
            func_06013af0(&D_0607459c[k], i, n);
        else if (func_060135c0(&D_0607459c[k], i, n))
            D_0607e06c = j;
    }
}
