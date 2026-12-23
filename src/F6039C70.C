#include "ENT.H"
#include "SPAWN.H"
extern ent_t *D_06074a2c;
extern short D_060b1270[];
extern int D_060b1540, D_060c2620;
extern int func_06013018(), func_0604b75c(), func_0604b710();
extern void func_0601358c(), func_0601df28(), func_0602a664();
#define KIND(e) (*(unsigned char *)((char *)(e) + 26))

/* pad that throws the player up or along */
void func_06039c70(ent_t *e, int msg, ent_t *who)
{
    switch (msg) {
    case 11:
        if (who == e)
            func_0601358c(e->info);
        break;
    case 21:
        if (who != D_06074a2c)
            break;
        if (S8(e, 27) & 1) {
            if (who->info->vel.y <= 100)
                break;
            if (!e->f60) {
                func_0601df28(e, D_060b1270[97]);
                func_0602a664(e, D_060b1540);
                e->f60 = 25;
            }
            D_06074a2c->info->f52 = 0;
            if (KIND(e) == 180)
                D_06074a2c->info->vel.y = 0x1e0000;
            else if (KIND(e) == 90) {
                if (S8(e, 27) & 4) {
                    D_06074a2c->info->vel.x = func_0604b75c(func_06013018(e->info->f32 + 0x5a0000)) << 6;
                    D_06074a2c->info->vel.z = func_0604b710(func_06013018(e->info->f32 + 0x5a0000)) << 6;
                } else {
                    D_06074a2c->info->vel.x = func_0604b75c(func_06013018(e->info->f32 + 0x5a0000)) << 5;
                    D_06074a2c->info->vel.z = func_0604b710(func_06013018(e->info->f32 + 0x5a0000)) << 5;
                }
            }
        } else {
            if (S8(e, 27) & 2)
                who->info->f52 = 0x5000;
            if (KIND(e) > 100)
                D_06074a2c->info->vel.y = 0x1e0000;
            else if (KIND(e) < 100) {
                if (S8(e, 27) & 4) {
                    D_06074a2c->info->vel.x = func_0604b75c(func_06013018(e->info->f32 + 0x5a0000)) << 6;
                    D_06074a2c->info->vel.z = func_0604b710(func_06013018(e->info->f32 + 0x5a0000)) << 6;
                } else {
                    D_06074a2c->info->vel.x = func_0604b75c(func_06013018(e->info->f32 + 0x5a0000)) << 5;
                    D_06074a2c->info->vel.z = func_0604b710(func_06013018(e->info->f32 + 0x5a0000)) << 5;
                }
            }
        }
        break;
    case 0:
        if (e->f60)
            e->f60--;
        else
            func_0602a664(e, D_060c2620);
        break;
    }
}
