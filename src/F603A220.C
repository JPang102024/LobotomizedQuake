#include "ENT.H"
#include "SPAWN.H"
extern short *D_060b0a20, *D_060b0a0c;
extern short (*D_060b0a30)[4];
extern int D_0606494c;
extern int D_0607e070[];
extern int func_0601287c(), func_0604c5c4();
extern void func_0601358c(), func_0601e044(), func_0601e084(), func_0601d704(), func_0602a7c4();
#define SOUND(n) (D_060b0a30[D_060b0a0c[D_060b0a20[e->kind]]][n])
#define MOVING(i) ((i)->vel.x || (i)->vel.y || (i)->vel.z)

/* pushed object: moves towards whoever it follows */
void func_0603a220(ent_t *e, int msg, int who, int arg)
{
    int x, y, z, d, s, n;

    switch (msg) {
    case 11:
        if ((ent_t *)who == e)
            func_0601358c(e->info);
        break;
    case 20:
        S16(e, 34) = who;
        e->f28 = arg;
        break;
    case 0:
        if (e->f28) {
            x = ((ent_t *)e->f28)->info->pos.x - e->info->pos.x;
            y = ((ent_t *)e->f28)->info->pos.y - e->info->pos.y;
            z = ((ent_t *)e->f28)->info->pos.z - e->info->pos.z;
            d = func_0601287c(x, y, z);
            d <<= 16;
            if (d > 0) {
                if (S16(e, 34) & 32)
                    s = 0;
                else if (S16(e, 34) & 64)
                    s = 2;
                else
                    s = 1;
                if (!MOVING(e->info)) {
                    if (SOUND(2) != -1)
                        func_0601e044(e, e->info, SOUND(2));
                    if (SOUND(6) != -1)
                        func_0601e044(e, e->info, SOUND(6));
                } else if ((S16(e, 32) & 31) == (D_0606494c & 31)) {
                    if (SOUND(6) != -1)
                        func_0601e084(e, e->info);
                }
                e->info->vel.x = func_0604c5c4(x, d) << s;
                e->info->vel.y = func_0604c5c4(y, d) << s;
                e->info->vel.z = func_0604c5c4(z, d) << s;
            } else {
                if (MOVING(e->info)) {
                    func_0601d704(e);
                    if (SOUND(10) != -1)
                        func_0601e044(e, e->info, SOUND(10));
                }
                e->info->vel.x = 0;
                e->info->vel.y = 0;
                e->info->vel.z = 0;
            }
        }
        func_06015310(e->info);
        n = func_060156c0(e->info);
        if (n != -1)
            func_0602a7c4(D_0607e070[n], 20, e, e);
        break;
    }
}
