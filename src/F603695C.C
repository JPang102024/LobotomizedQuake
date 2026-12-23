#include "ENT.H"
#include "PAD.H"
extern info_t *D_06074b74;
extern short *D_060b0a20;

/* the picture for what e is doing; some have one for each side it can be seen from */
void func_0603695c(ent_t *e)
{
    unsigned short v = ((short *)e->f20)[*(short *)&e->f24];
    int r;
    info_t *i;

    if (v >> 15) {
        r = func_06036770(e->info, D_06074b74);
        e->info->s70 = D_060b0a20[e->kind] + (v & 0x7fff) + r;
    } else
        e->info->s70 = v + D_060b0a20[e->kind];
}
