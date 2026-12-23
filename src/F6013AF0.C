#include "ENT.H"
#include "PAD.H"
typedef struct { unsigned short v[4]; short next, flags, pad[7], nx, ny, nz, pad2[4]; } wall_t;   /* 40 bytes */
extern v8_t *D_060745a0;
extern int D_0607e0fc, D_0607e118, D_0607e0f8, D_0607e11c, D_060662d0, D_0607e0cc, D_0607e114, D_0607e10c;
extern wall_t *D_0607e108, *D_0607e104;
extern short *D_0607e0c0;

/* the floor or ceiling w at pos: keep it if it is the closest one so far */
void func_06013af0(wall_t *w, vec_t *pos, int sect)
{
    vec_t v;
    int h;

    if (w->ny == 0x4000 || w->ny == -0x4000)
        h = D_060745a0[w->v[0]].b << 16;
    else {
        func_060125ec(w->v[0], &v);
        h = ((pos->x - v.x) >> 16) * (w->nx << 2) + ((pos->z - v.z) >> 16) * (w->nz << 2);
        h = v.y - func_0604c5c4(h, w->ny << 2);
    }
    if (w->ny > 0) {
        if (D_0607e0fc == 2)
            return;
        if (D_0607e0fc == 0) {
            D_0607e118 = h;
            D_0607e0f8 = h;
            D_0607e11c = sect;
            D_0607e108 = w;
            if (w->ny != 0x4000) {
                D_0607e0fc = 2;
                D_0607e0c0 = &w->nx;
            } else
                D_0607e0fc = 1;
        }
        if (h <= D_0607e118 + D_060662d0 && h <= pos->y + D_060662d0 && w->ny == 0x4000 && h > D_0607e0f8) {
            D_0607e0f8 = h;
            D_0607e108 = w;
            D_0607e11c = sect;
        }
    } else {
        if (D_0607e0cc == 2)
            return;
        if (D_0607e0cc == 0) {
            D_0607e114 = h;
            D_0607e10c = h;
            D_0607e104 = w;
            if (w->ny != -0x4000)
                D_0607e0cc = 2;
            else
                D_0607e0cc = 1;
        }
        if (h >= D_0607e114 - D_060662d0 && w->ny == -0x4000 && h < D_0607e10c) {
            D_0607e10c = h;
            D_0607e104 = w;
        }
    }
}
