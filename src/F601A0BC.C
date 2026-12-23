#include "ENT.H"
typedef struct { unsigned short v[4]; short next, flags, pad[7], nx, ny, nz, pad2[4]; } wall_t;   /* 40 bytes */
typedef struct { short clip[4]; int z; short s12, flags; int pad[11]; } view_t;    /* 60 bytes */
typedef struct { short x0, y0, x1, y1; int z; } box_t;                          /* 12 bytes */
typedef struct { short x, y; } pos_t;
extern sector_t *D_060745b8;
extern wall_t *D_0607459c;
extern view_t D_060a1f90[];
extern box_t D_06085780[];
extern info_t *D_06074b74;
extern int D_06063d64;
extern void func_060125ec(), func_0604c4e4(), func_060178d0(), func_0603caa8();

/* the part of the screen that each opening of sector n covers */
void func_0601a0bc(int n, void *view)
{
    pos_t p[4];
    vec_t v[4], t[4], u[4];
    sector_t *s = &D_060745b8[n];
    wall_t *w;
    int i, d, k, any, clip, x0, y0, x1, y1, mx, my, mz, cx, cy, cz, c;

    D_060a1f90[n].flags |= 4;
    for (i = s->first; i <= s->last; i++) {
        w = &D_0607459c[i];
        if (w->next == -1)
            break;
        D_06085780[i].x0 = -32000;
        if (w->flags & 0x208)
            continue;
        if (w->next == D_06074b74->sect)
            continue;
        func_060125ec(w->v[0], &v[0]);
        d = ((D_06074b74->pos.x - v[0].x) >> 16) * w->nx + ((D_06074b74->pos.y - v[0].y) >> 16) * w->ny + ((D_06074b74->pos.z - v[0].z) >> 16) * w->nz;
        d <<= 2;
        if (n != D_06074b74->sect && d <= 0)
            continue;
        func_060125ec(w->v[1], &v[1]);
        func_060125ec(w->v[2], &v[2]);
        func_060125ec(w->v[3], &v[3]);
        if (w->ny == 0 && v[0].y == v[3].y && v[0].y == v[2].y && v[0].y == v[1].y)
            continue;
        for (k = 0; k < 4; k++)
            func_0604c4e4(view, &v[k], &t[k]);
        if (t[0].z < -0x10000 && t[1].z < -0x10000 && t[2].z < -0x10000 && t[3].z < -0x10000)
            continue;
        if (t[0].z <= 0x1fffff || t[1].z <= 0x1fffff || t[2].z <= 0x1fffff || t[3].z <= 0x1fffff)
            any = 1;
        else
            any = 0;
        if (d <= 0x2fffff && any)
            clip = 0;
        else {
            if (any) {
                func_060178d0(t, u, 0x200000);
                for (k = 0; k < 4; k++)
                    func_0603caa8(&u[k], &p[k]);
            } else
                for (k = 0; k < 4; k++)
                    func_0603caa8(&t[k], &p[k]);
            clip = 1;
            if (!func_060177e4(p, &D_060a1f90[D_06074b74->sect]))
                continue;
        }
        if (!clip) {
            x0 = -160;
            y0 = -110;
            x1 = 160;
            y1 = D_06063d64;
        } else {
            x0 = y0 = 1000;
            x1 = y1 = -1000;
            for (k = 0; k < 4; k++) {
                if (p[k].x < x0)
                    x0 = p[k].x;
                if (p[k].x > x1)
                    x1 = p[k].x;
                if (p[k].y < y0)
                    y0 = p[k].y;
                if (p[k].y > y1)
                    y1 = p[k].y;
            }
        }
        D_06085780[i].x0 = x0;
        D_06085780[i].y0 = y0;
        D_06085780[i].x1 = x1;
        D_06085780[i].y1 = y1;
        mz = my = mx = 0x7fffffff;
        cx = cy = cz = 0;
        for (k = 0; k < 4; k++) {
            c = t[k].x;
            if (c < 0)
                c = -c;
            else
                cx++;
            if (c < mx)
                mx = c;
            c = t[k].y;
            if (c < 0)
                c = -c;
            else
                cy++;
            if (c < my)
                my = c;
            c = t[k].z;
            if (c < 0)
                c = -c;
            else
                cz++;
            if (c < mz)
                mz = c;
        }
        if (cx && cx != 4)
            mx = 0;
        if (cy && cy != 4)
            my = 0;
        if (cz && cz != 4)
            mz = 0;
        D_06085780[i].z = func_060128ac(mx, my, mz);
    }
}
