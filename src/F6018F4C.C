typedef struct { short x, y, z, light; } vert_t;
typedef struct { int xy; short shade; short pad; } point_t;
typedef struct { unsigned char v[4], pic; } quad_t;
typedef struct { short a[9], quad0, quad1; unsigned short vert0, vert1; short pad; } sect_t;     /* 28 bytes */
typedef struct { int xy[4]; short shade[4]; } spr_t;
extern vert_t *D_060745a0;
extern quad_t *D_06074580;
extern int D_06063d6c, D_060b09f0, D_06063d74;
extern unsigned short D_0609fd60[][33];
extern unsigned short func_060185e8();
extern short func_06016c40();
extern void func_0603cc5c(), func_06034efc();

/* transform and draw the small quads of a sector */
void func_06018f4c(sect_t *s, int view, short *clip)
{
    spr_t p;
    point_t buf[512];
    short last, cached;
    int i, f, a;

    last = cached = -1;
    func_0603cc5c(&D_060745a0[s->vert0], view, s->vert1 - s->vert0 + 1, buf,
                  D_060b09f0 || D_06063d74 ? func_060185e8 : 0, D_0609fd60[D_06063d6c]);
    for (i = s->quad0; i <= s->quad1; i++) {
        a = D_06074580[i].v[0];
        p.shade[0] = buf[a].shade;
        f = 0x8000;
        f &= (unsigned short)buf[a].shade;
        p.xy[0] = buf[a].xy;
        a = D_06074580[i].v[1];
        p.shade[1] = buf[a].shade;
        f &= (unsigned short)buf[a].shade;
        p.xy[1] = buf[a].xy;
        a = D_06074580[i].v[2];
        p.shade[2] = buf[a].shade;
        f &= (unsigned short)buf[a].shade;
        p.xy[2] = buf[a].xy;
        a = D_06074580[i].v[3];
        p.shade[3] = buf[a].shade;
        f &= (unsigned short)buf[a].shade;
        p.xy[3] = buf[a].xy;
        if (f)
            continue;
        if (func_060177e4(&p, clip)) {
            if (D_06074580[i].pic != last) {
                last = D_06074580[i].pic;
                cached = func_06016c40(D_06074580[i].pic);
            }
            func_06034efc(cached, &p, p.shade, 0);
        }
    }
}
