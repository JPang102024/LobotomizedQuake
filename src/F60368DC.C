#include "ENT.H"
#include "PAD.H"
extern ent_t *D_06074a2c;

/* the player, if within dist of p and visible from it */
ent_t *func_060368dc(vec_t *p, int dist)
{
    info_t *i = D_06074a2c->info;

    if (func_060128ac(p->x - i->pos.x, p->y - i->pos.y, p->z - i->pos.z) > dist)
        return 0;
    if (func_0602c7d8(p, D_06074a2c->info) == 0)
        return 0;
    return D_06074a2c;
}
