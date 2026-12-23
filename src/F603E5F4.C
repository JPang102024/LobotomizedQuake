#include "PAD.H"
typedef struct { int x, y, z; } vec_t;
typedef struct part {
    unsigned char wait, life, r, g, b, dr, dg, db;
    vec_t pos, vel;
    struct part *next;
    short sect;
} part_t;
extern part_t *D_0607441c, *D_0607347c[];
extern int D_06074420;
extern int func_0602c79c();

/* work out when the particle reaches the edge of its sector; drop it if it is outside */
static __inline__ void aim(part_t *p, int sect)
{
    int hit, t;
    part_t *q;

    t = func_0602c79c(&p->vel, &p->pos, sect, &hit);
    if (!t) {
        q = D_0607347c[sect];
        if (q == p)
            D_0607347c[sect] = p->next;
        else {
            while (q->next != p)
                q = q->next;
            q->next = p->next;
        }
        p->next = D_0607441c;
        D_0607441c = p;
        D_06074420--;
        return;
    }
    if (hit == sect)
        p->sect = -1;
    else
        p->sect = hit;
    p->wait = (t + 0x8000) >> 16;
}

/* new particle that fades from one colour to another over its life */
void func_0603e5f4(vec_t *pos, int sect, vec_t *vel, int life, char r, char g, char b, char r2, char g2, char b2)
{
    part_t *p = D_0607441c, *q;

    if (!p)
        return;
    q = p;
    D_06074420++;
    D_0607441c = p->next;
    p->pos = *pos;
    p->vel = *vel;
    p->life = life;
    p->next = D_0607347c[sect];
    p->r = r;
    p->g = g;
    p->b = b;
    p->dr = (r2 - p->r) / life;
    p->dg = (g2 - p->g) / life;
    p->db = (b2 - p->b) / life;
    D_0607347c[sect] = p;
    if (p->vel.x || p->vel.y || p->vel.z)
        aim(q, sect);
    else {
        p->sect = -2;
        p->wait = -1;
    }
}
MORE_FOLLOWS
