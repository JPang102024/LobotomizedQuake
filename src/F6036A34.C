#include "ENT.H"
#include "PAD.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a8c0(), func_0602a664(), func_0602a9b4();
extern unsigned short func_0601312c();
typedef struct m { short kind, type; char pad[24]; short hp, s30; struct m *target; } mon_t;
extern void func_0600ead8();

/* damage: 0 = alive, 1 = killed, 2 = gibbed */
int func_06036a34(mon_t *m, int dmg, mon_t *by, int gib)
{
    mon_t *o, *shot = by;

    m->hp = m->hp - dmg;
    if (by->type == 5 && by != m && by->kind != m->kind)
        m->target = by;
    if (shot->type == 4) {
        o = *(mon_t **)&shot->hp;
        if (o && o->type == 5 && o != m && o->kind != m->kind)
            m->target = o;
    }
    if (m->hp <= 0) {
        if (dmg + m->hp > 0) {
            if (m->hp < gib) {
                func_0600ead8();
                return 2;
            }
            if (m->kind != 249)
                func_0600ead8();
            return 1;
        }
    }
    return 0;
}
