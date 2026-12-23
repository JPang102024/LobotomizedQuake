#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
#include "READ16.H"

/* read an entity's position and angle (0 = skip them) */
void func_0602a9b4_(void);

/* read a place and a direction from the level's list into i, or skip them */
void func_0602a9b4(i)
info_t *i;
{
    if (i == 0) {
        D_0606a490 += 8;
        return;
    }
    i->pos.x = read16() << 16;
    i->pos.y = read16() << 16;
    i->pos.z = read16() << 16;
    i->f32 = func_06013018(read16() * 0x1680);
}
