typedef struct { int x, y, z; } vec_t;
typedef struct part {
    char wait, life;
    unsigned char r, g, b, dr, dg, db;
    vec_t pos, vel;
    struct part *next;
    short sect;
} part_t;
extern part_t *D_0607441c, *D_0607347c[1000];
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

/* move and fade all the particles by one step */
void func_0603e44c(void)
{
    int i;
    part_t *p, *prev, *next;

    if (!D_06074420)
        return;
    for (i = 0; i < 1000; i++) {
        prev = 0;
        for (p = D_0607347c[i]; p; p = next) {
            next = p->next;
            if (--p->life <= 0 || (p->wait <= 1 && p->sect == -1)) {
                if (prev)
                    prev->next = p->next;
                else
                    D_0607347c[i] = p->next;
                p->next = D_0607441c;
                D_0607441c = p;
                continue;
            }
            p->r += p->dr;
            p->g += p->dg;
            p->b += p->db;
            if (p->sect != -2) {
                p->pos.x += p->vel.x;
                p->pos.y += p->vel.y;
                p->pos.z += p->vel.z;
                if (--p->wait <= 0) {
                    if (prev)
                        prev->next = p->next;
                    else
                        D_0607347c[i] = p->next;
                    p->next = D_0607347c[p->sect];
                    D_0607347c[p->sect] = p;
                    aim(p, p->sect);
                    continue;
                }
            }
            prev = p;
        }
    }
}
