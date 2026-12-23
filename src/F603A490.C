#include "ENT.H"
#include "SPAWN.H"
typedef struct { int first, f4, n, f12, scale; vec_t mid; int pad[5]; } model_t;     /* 52 bytes */
typedef struct { signed char x, y, z; } pt_t;
extern short *D_060b0a0c;
extern v8_t *D_060b0a30, *D_060b0a1c;
extern model_t *D_060b09f8;
extern pt_t *D_060b0a28;
typedef struct { short kind, type; int f4, f8, f12; info_t *info; int f20, f24, f28; short id, s34, link, w, h, d; } push_t;
extern int D_060b1540;
extern short D_06064c28[];
extern push_t *func_0602a7a0();
extern info_t *func_060134a4();
extern void func_0602a684(), func_0603a220(), func_06036d28(), func_06013ea8();

/* object that can be pushed; its size comes from the points of its model */
push_t *func_0603a490(parm_t *p, int kind)
{
    push_t *e = func_0602a7a0(func_0603a220, kind, 1);
    int i, m;

    func_0602a684(e, D_060b1540);
    e->info = func_060134a4(p->sect, 0x10000, 0x10000, 0, 0, 0x22000007, e);
    func_06037850(e, p);
    e->info->pos = p->pos;
    e->info->f32 = p->ang;
    e->link = (unsigned char)p->link;
    if ((unsigned char)p->flags != 136) {
        switch (kind) {
        case 255: func_0603a03c(p, 256); break;
        case 257: func_0603a03c(p, 258); break;
        case 259: func_0603a03c(p, 260); break;
        case 261: func_0603a03c(p, 262); break;
        case 263: func_0603a03c(p, 264); break;
        }
    }
    e->f20 = (int)D_06064c28;
    func_06036d28(e, 1);
    e->info->f76 = 0;
    e->info->f80 = 0;
    e->id = D_06064950++;
    e->f28 = 0;
    e->w = e->h = e->d = 0;
    m = D_060b0a1c[D_060b0a30[e->info->f40 + D_060b0a0c[e->info->s70]].a].c;
    for (i = D_060b09f8[m].first; i < D_060b09f8[m].first + D_060b09f8[m].n; i++) {
        if (D_060b0a28[i].x > e->w)
            e->w = D_060b0a28[i].x;
        if (D_060b0a28[i].y > e->h)
            e->h = D_060b0a28[i].y;
        if (D_060b0a28[i].z > e->d)
            e->d = D_060b0a28[i].z;
    }
    func_06013ea8(e);
    e->info->s74 = 16;
    return e;
}
