#include "ENT.H"
#include "FIXED.H"
extern vec_t *D_060b09f4, *D_06074b74;
extern int D_06074c80[];
extern int func_06013018(), func_06012d04();
extern unsigned short func_0601312c();
extern void func_06013054();
#define SPREAD ((func_0601312c() & 0x3fff) + 0xe090)
#define CLAMP(x) ((x) < -0x10000 ? -0x10000 : (x) > 0x10000 ? 0x10000 : (x))
#define SQ(x) ((x) * (x))

/* direction to shoot in: along the view, or towards the auto-aim target if there is one */
void func_06032820(vec_t *out, int yaw, int pitch, int spread)
{
    int d;

    if (!D_060b09f4) {
        func_06013054(func_06013018(D_06074c80[0] + yaw), func_06013018(D_06074c80[1] + pitch), out);
        return;
    }
    out->x = D_060b09f4->x - D_06074b74->x;
    out->y = D_060b09f4->y - D_06074b74->y;
    out->z = D_060b09f4->z - D_06074b74->z;
    if (spread) {
        out->x = FIXED_MUL(out->x, SPREAD);
        out->y = FIXED_MUL(out->y, SPREAD);
        out->z = FIXED_MUL(out->z, SPREAD);
    }
    d = func_06012d04(SQ((D_06074b74->x - D_060b09f4->x) >> 16) + SQ((D_06074b74->y - D_060b09f4->y) >> 16)
                    + SQ((D_06074b74->z - D_060b09f4->z) >> 16), 0);
    out->x /= d;
    out->x = CLAMP(out->x);
    out->y /= d;
    out->y = CLAMP(out->y);
    out->z /= d;
    out->z = CLAMP(out->z);
}
