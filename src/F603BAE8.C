#include "ENT.H"
#include "SPAWN.H"
extern int D_060c2620, D_060b1540;
extern void func_0602a684(), func_0602a664(), func_0601df28();
extern short D_060b0a40[];
typedef struct { unsigned short v[4]; short sect, flags, a12, quad, a16, first, last, a22, a24, nx, ny, nz; int d; void *obj; } wall_t;   /* 40 bytes */
typedef struct { unsigned short first; unsigned char w, h; int pad[10]; } grid_t;       /* 44 bytes */
typedef struct { unsigned char v[4], pic; } quad_t;
extern wall_t *D_0607459c;
extern grid_t *D_0607458c;
extern unsigned char *D_06074590;
extern quad_t *D_06074580;
extern short *D_060b0a0c, *D_060b0a20;
extern v8_t *D_060b0a30, *D_060b0a1c;
extern button_t *func_0602a7a0();
extern void func_0603b7f8();

typedef struct {
    short kind, type; int f4, f8, f12; short wall, state, id, s22; unsigned char *pic; short frame, stage, out[4], in[4], side, s50; vec_t pos; char f64, f65; short when;
} button_t;

/* wall button: finds the picture on the wall that it changes */
button_t *func_0603bae8(int kind)
{
    button_t *e = func_0602a7a0(func_0603b7f8, kind, 6);
    wall_t *w;
    int j, pic;

    e->wall = func_0602a944();
    D_0607459c[e->wall].obj = e;
    e->pos.x = func_0602a944() << 16;
    e->pos.y = func_0602a944() << 16;
    e->pos.z = func_0602a944() << 16;
    e->side = (char)func_0602a924();
    e->when = (char)func_0602a924();
    e->in[0] = func_0602a944();
    e->out[0] = func_0602a944();
    e->in[1] = func_0602a944();
    e->out[1] = func_0602a944();
    e->stage = D_060b0a20[e->kind] + e->side * 2;
    e->frame = 0;
    e->state = 0;
    e->id = D_06064950++;
    e->f64 = 0;
    func_0602a684(e, D_060b1540);
    e->pic = 0;
    if (kind == 148)
        return e;
    w = &D_0607459c[e->wall];
    pic = D_060b0a1c[D_060b0a30[D_060b0a0c[D_060b0a20[e->kind]]].a].c;
    if (w->quad != -1) {
        grid_t *q = &D_0607458c[w->quad];

        for (j = q->first + 1; j < q->first + q->w * (q->h + q->h); j += 2)
            if (D_06074590[j] == pic) {
                e->pic = &D_06074590[j];
                break;
            }
    }
    if (w->first >= 0) {
        for (j = w->first; j <= w->last; j++)
            if (D_06074580[j].pic == pic) {
                e->pic = &D_06074580[j].pic;
                break;
            }
    }
    if (D_060b0a0c[e->stage] == D_060b0a0c[e->stage + 1] - 1 && e->side == 0)
        func_0602a684(e, D_060c2620);
    return e;
}

/* sound source that plays now and then and can be switched on and off */
void func_0603bd38(ent_t *me, int msg, int who)
{
    ent_t *e = me;

    switch (msg) {
    case 0:
        if (--me->f28 < 0) {
            me->f28 = 300;
            func_0601df28(1211, D_060b0a40[1] + 19);
        }
        break;
    case 12:
        if (S16(me, 18) == 0 && S16(me, 22) && S16(me, 22) == who) {
            S16(me, 18) = 1;
            func_0602a664(me, D_060b1540);
        } else if (S16(e, 18) && S16(e, 24) && S16(e, 24) == who) {
            S16(e, 18) = 0;
            func_0602a664(me, D_060c2620);
        }
        break;
    }
}
