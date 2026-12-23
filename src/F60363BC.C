#include "ENT.H"
#include "PAD.H"
extern sector_t *D_060745b8;
extern info_t *D_06074b74;
extern void func_060153a8();

/* move the player to the centre of sector n */
void func_060363bc(int n)
{
    vec_t v;

    v.x = D_060745b8[n].x << 16;
    v.y = D_060745b8[n].y << 16;
    v.z = D_060745b8[n].z << 16;
    v.y += D_06074b74->radius - func_0601261c(n, &v);
    func_060153a8(D_06074b74, n, &v);
}
