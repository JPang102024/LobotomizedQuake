typedef struct { short x, y, z, light; } vert_t;
typedef struct { int xy; short shade; short pad; } point_t;
typedef struct { unsigned char v[4], pic; } quad_t;
typedef struct { short a[9], quad0, quad1; unsigned short vert0, vert1; short pad; } sect_t;     /* 28 bytes */
typedef struct { int xy[4]; short shade[4]; short pic, flags; } spr_t;          /* 28 bytes */
extern vert_t *D_060745a0;
extern quad_t *D_06074580;
extern point_t *D_06063d84;
extern spr_t *D_06063d80;
extern int D_06063d70, D_06069df4, D_06063d78, D_06085770;
extern unsigned short D_0609fd60[][33];
extern unsigned short func_06018774();
extern void func_0603cc5c();

/* slave CPU: transform the small quads of a sector and put them in the list */
void func_0601983c(sect_t *s, int view, short *clip)
{
    int i, f, a, n;
    spr_t *p;

    n = s->quad1 - s->quad0;
    if (D_06085770 + n + 51 > 1300)
        return;
    func_0603cc5c(&D_060745a0[s->vert0], view, s->vert1 - s->vert0 + 1, D_06063d84,
                  D_06069df4 || D_06063d78 ? func_06018774 : 0, D_0609fd60[D_06063d70]);
    p = &D_06063d80[D_06085770];
    for (i = s->quad0; i <= s->quad1; i++) {
        f = 0x8000;
        a = D_06074580[i].v[0];
        p->shade[0] = D_06063d84[a].shade;
        f &= (unsigned short)D_06063d84[a].shade;
        p->xy[0] = D_06063d84[a].xy;
        a = D_06074580[i].v[1];
        p->shade[1] = D_06063d84[a].shade;
        f &= (unsigned short)D_06063d84[a].shade;
        p->xy[1] = D_06063d84[a].xy;
        a = D_06074580[i].v[2];
        p->shade[2] = D_06063d84[a].shade;
        f &= (unsigned short)D_06063d84[a].shade;
        p->xy[2] = D_06063d84[a].xy;
        a = D_06074580[i].v[3];
        p->shade[3] = D_06063d84[a].shade;
        f &= (unsigned short)D_06063d84[a].shade;
        p->xy[3] = D_06063d84[a].xy;
        p->pic = D_06074580[i].pic;
        p->flags = 0;
        if (f)
            continue;
        if (func_060177e4(p, clip)) {
            D_06085770++;
            p++;
        }
    }
}
