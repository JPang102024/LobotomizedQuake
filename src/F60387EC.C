#include "ENT.H"
#include "SPAWN.H"
#include "MKENT.H"
typedef struct { unsigned short v[4]; short sect, flags, a12, quad, a16, first, last, a22, a24, nx, ny, nz; int d; void *obj; } wall_t;   /* 40 bytes */
typedef struct { unsigned short first; unsigned char w, h; int pad[10]; } grid_t;       /* 44 bytes */
typedef struct { unsigned char v[4], pic; } quad_t;
extern wall_t *D_0607459c;
extern grid_t *D_0607458c;
extern unsigned char *D_06074590;
extern quad_t *D_06074580;
extern short *D_060b0a0c, *D_060b0a20;
extern v8_t *D_060b0a30, *D_060b0a1c;
typedef struct { int pad[11], pic, pad2; } model_t;     /* 52 bytes */
extern sector_t *D_060745b8;
extern model_t *D_060b09f8;
extern short D_06064b6a[];
extern ent_t *func_0602a7a0();
extern info_t *func_060134a4();
extern void func_06038630();

typedef struct { char pad[24]; short s24, s26, s28, s30; int f32; short s36, s38, s40, s42; int x, y, z; } sw_t;
#define SW(e) ((sw_t *)(e))

/* switch on a wall: finds the wall that shows its picture */
ent_t *func_060387ec(int kind)
{
    ent_t *e = func_0602a7a0(func_06038630, kind, 6);
    wall_t *w;
    int i, j, pic;
    int x, y, z;

    SW(e)->s42 = func_0602a944();
    SW(e)->s40 = func_0602a944();
    SW(e)->x = func_0602a944() << 16;
    SW(e)->y = func_0602a944() << 16;
    SW(e)->z = func_0602a944() << 16;
    e->info = func_060134a4(SW(e)->s42, 0x10000, 0, 0, 0, 0x2000027, e);
    if (!e->info)
        return 0;
    SW(e)->s24 = 0;
    SW(e)->s28 = D_06064950++;
    e->f20 = (int)D_06064b6a;
    func_06036d28(e, 0);
    func_0602a684(e, D_060b0a0c[SW(e)->s38] == D_060b0a0c[SW(e)->s38 + 1] - 1 ? D_060c2620 : D_060b1540);
    pic = D_060b09f8[D_060b0a1c[D_060b0a30[D_060b0a0c[D_060b0a20[e->kind]]].a].c].pic;
    SW(e)->f32 = 0;
    w = 0;
    for (i = D_060745b8[SW(e)->s42].first; i <= D_060745b8[SW(e)->s42].last; i++) {
        w = &D_0607459c[i];
        if (w->quad != -1) {
            grid_t *q = &D_0607458c[w->quad];

            for (j = q->first + 1; j < q->first + q->w * (q->h << 1); j += 2)
                if (D_06074590[j] == pic) {
                    SW(e)->f32 = (int)&D_06074590[j];
                    SW(e)->s26 = i;
                    break;
                }
        } else {
            for (j = w->first; j <= w->last;) {
                if (D_06074580[j].pic == pic) {
                    SW(e)->f32 = (int)&D_06074580[j].pic;
                    SW(e)->s26 = i;
                    break;
                }
                j++;
            }
        }
        if (SW(e)->f32)
            break;
    }
    w->obj = e;
    e->info->pos.x = SW(e)->x;
    e->info->pos.y = SW(e)->y;
    e->info->pos.z = SW(e)->z;
    x = w->nx << 2;
    y = w->ny << 2;
    z = w->nz << 2;
    e->info->f76 = func_0601282c(z, x);
    e->info->f80 = func_0601282c(func_0601287c(x, 0, z), y);
    return e;
}
