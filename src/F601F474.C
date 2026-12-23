#include "ENT.H"
#include "PAD.H"
extern ent_t *D_060c2620;
extern void func_0601358c(), func_0602a664();

/* piece that falls and stays lying on the ground */
void func_0601f474(ent_t *e, int msg, ent_t *who)
{
    switch (msg) {
    case 5:
        break;
    case 11:
        if (who == e)
            func_0601358c(e->info);
        break;
    case 0:
        if (e->f32 == 0 && (func_06015310(e->info) & 0x20000)) {
            e->info->vel.x = 0;
            e->info->vel.y = 0;
            e->info->vel.z = 0;
            e->f32 = (ent_t *)1;
            e->info->flags |= 32;
            func_0602a664(e, D_060c2620);
        }
        break;
    }
}
