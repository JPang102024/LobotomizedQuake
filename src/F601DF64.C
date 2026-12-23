#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
extern info_t *D_06074b74;

/* volume and pan for a sound at i, heard by the player */
void func_0601df64(info_t *i, int *vol, int *pan)
{
    int d, a, b;

    d = func_060128ac(i->pos.x - D_06074b74->pos.x, i->pos.y - D_06074b74->pos.y, i->pos.z - D_06074b74->pos.z) >> 16;
    d >>= 5;
    d -= 15;
    *vol = d;
    if (d > 255)
        return;
    if (d < 0)
        *vol = 0;
    if (func_0602d700()) {
        a = func_0601282c(D_06074b74->pos.x - i->pos.x, D_06074b74->pos.z - i->pos.z);
        b = D_06074b74->f32 - 0x5a0000;
        a = -func_06013018(a - b);
        if (a > 0x5a0000)
            a = 0xb40000 - a;
        if (a < -0x5a0000)
            a = -0xb40000 - a;
        d = (unsigned)abs(a) >> 19;
        *pan = d;
        if (a < 0)
            *pan = d | 16;
    } else
        *pan = 0;
}
