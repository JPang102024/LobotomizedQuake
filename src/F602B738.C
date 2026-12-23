#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
#include "FIXED.H"
typedef struct { vec_t pos, vel; int pad[8]; ent_t *owner; } body_t;
extern ent_t *D_06074a2c;

/* hurt b's owner; when it is the player, also push it along dir */
void func_0602b738(body_t *b, ent_t *by, int amount, int *dir)
{
    int k;

    b->owner->think(b->owner, 10, amount, by);
    if (dir && b->owner == D_06074a2c
        && (by == b->owner || ((by->kind & 43) && (ent_t *)by->f28 == b->owner))) {
        k = func_0604c5c4(amount << 16, 0x70000);
        b->vel.x += FIXED_MUL(dir[0], k);
        b->vel.y += FIXED_MUL(dir[1], k);
        b->vel.z += FIXED_MUL(dir[2], k);
    }
}
