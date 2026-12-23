#include "ENT.H"
#include "SPAWN.H"
typedef struct { int a[21]; } body_t;       /* 84 bytes */
extern body_t D_06074cc0[];
extern short func_0601312c();
extern int func_060128ac(), func_0604c5c4(), func_06015310(), func_060153a8();
extern void func_0601358c(), func_0602a810();
#define PART(e, i) (((info_t **)((char *)(e) + 36))[i])

/* homing bolt: its five images follow in its track */
void func_06020390(ent_t *e, int msg, ent_t *who)
{
    int i, n, d, r;
    vec_t v;

    switch (msg) {
    case 11:
        if (who == (ent_t *)e->f60)
            e->f60 = 0;
        if (who != e)
            break;
        func_0601358c(e->info);
        for (i = 0; i < 5; i++)
            func_0601358c(PART(e, i));
        break;
    case 0:
        if (!e->f60 || S32(e, 32)++ > 120) {
            func_0602a810(e);
            break;
        }
        for (n = 0; n < 2; n++) {
            for (i = 0; i < 5; i++) {
                PART(e, i)->f32 = PART(e, i)->pos.x;
                PART(e, i)->f36 = PART(e, i)->pos.y;
                PART(e, i)->f40 = PART(e, i)->pos.z;
            }
            e->info->f32 = e->info->pos.x;
            e->info->f36 = e->info->pos.y;
            e->info->f40 = e->info->pos.z;
            for (i = 4; i; i--) {
                func_060153a8(PART(e, i), PART(e, i - 1)->sect, PART(e, i - 1));
                PART(e, i)->flags = PART(e, i - 1)->flags;
            }
            func_060153a8(PART(e, 0), e->info->sect, e->info);
            v.x = ((ent_t *)e->f60)->info->pos.x - e->info->pos.x;
            v.y = ((ent_t *)e->f60)->info->pos.y - e->info->pos.y;
            v.z = ((ent_t *)e->f60)->info->pos.z - e->info->pos.z;
            d = func_060128ac(v.x, v.y, v.z);
            d /= 16;
            v.x = func_0604c5c4(v.x, d) + ((short)func_0601312c() << 4);
            v.y = func_0604c5c4(v.y, d) + ((short)func_0601312c() << 4);
            v.z = func_0604c5c4(v.z, d) + ((short)func_0601312c() << 4);
            e->info->vel = v;
            r = func_06015310(e->info);
            if ((r & 0x80000) && D_06074cc0[r & 0xffff].a[14] != e->f28) {
                func_0602a810(e);
                break;
            }
        }
        break;
    }
}
