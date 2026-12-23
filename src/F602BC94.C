#include "ENT.H"
#include "PAD.H"
typedef struct { char pad[16]; short area; } mover_t;
extern area_t *D_060745b4;
extern sector_t *D_060745b8;
extern void func_0601e044();

static __inline__ void area_centre(int n, vec_t *v)
{
    v->x = D_060745b8[D_060745b4[n].obj].x << 16;
    v->y = D_060745b8[D_060745b4[n].obj].y << 16;
    v->z = D_060745b8[D_060745b4[n].obj].z << 16;
}

/* sound from the middle of a moving part of the level */
void func_0602bc94(mover_t *m, int snd)
{
    vec_t v;

    area_centre(m->area, &v);
    func_0601e044(m, &v, snd);
}
