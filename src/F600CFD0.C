#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
extern info_t *D_06074b74;
extern int D_06074c80[2], D_06074bc0;
extern ent_t *D_06074a08, *D_06074c6c, *D_06074a2c;
extern void func_06037880();

/* the player takes over the next body */
void func_0600cfd0(void)
{
    parm_t p;
    ent_t *e;
    info_t *i;

    p.sect = D_06074b74->sect;
    p.pos = D_06074b74->pos;
    p.ang = func_06013018(D_06074c80[0]);
    p.flags = func_06013018(D_06074c80[1] + 0x5a0000) >> 16;
    p.link = 0;
    e = (ent_t *)func_0603794c(&p);
    if (e) {
        if (D_06074bc0 > 1) {
            if (e == D_06074a08) {
                if ((ent_t *)e->f28 == D_06074c6c)
                    D_06074a08 = e->f32;
                else
                    D_06074a08 = (ent_t *)e->f28;
            }
            if (e == D_06074c6c)
                D_06074c6c = (ent_t *)e->f28;
            e->f32->f28 = e->f28;
            ((ent_t *)e->f28)->f32 = e->f32;
        } else {
            D_06074a08 = 0;
            D_06074c6c = 0;
        }
        D_06074bc0--;
    }
    func_06037880(e, 0, 0, 0);
    D_06074a2c->info->pos.y += 0x27100000;
    i = e->info;
    if (i) {
        D_06074b74 = i;
        D_06074c80[0] = i->f76;
        D_06074c80[1] = i->f80;
    }
}
