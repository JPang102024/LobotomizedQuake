#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
typedef struct { unsigned short v[4]; short pad[16]; } wall_t;
typedef struct { char pad[16]; short wall, state, id, s22; vec_t mid; } wm_t;
extern wall_t *D_0607459c;
extern int D_06064950;
extern void func_0602935c();

/* make a wall that opens for the player with the rune; m->mid is its middle */
wm_t *func_060294b8(int wall)
{
    wm_t *m = (wm_t *)func_0602a7a0(func_0602935c, 66, 6);
    vec_t sum, v;
    int i;

    func_0602a684(m, D_060b1540);
    m->id = D_06064950++;
    m->wall = wall;
    m->state = 0;
    sum.x = 0;
    sum.y = 0;
    sum.z = 0;
    for (i = 0; i < 4; i++) {
        func_060125ec(D_0607459c[wall].v[i], &v);
        sum.x += v.x;
        sum.y += v.y;
        sum.z += v.z;
    }
    sum.x >>= 2;
    sum.y >>= 2;
    sum.z >>= 2;
    m->mid = sum;
    return m;
}
