typedef struct p { char c0, pad[7]; int pos[3], vel[3]; struct p *next; short s36; } prt_t;
extern prt_t *D_0607347c[], *D_0607441c;
extern int D_06074420;

/* move a particle; free it when it leaves the level */
void func_0603e2a8(int sect, prt_t *p)
{
    int n, r;
    prt_t *q;

    r = func_0602c79c(p->vel, p->pos, sect, &n);
    if (r == 0) {
        q = D_0607347c[sect];
        if (q == p)
            D_0607347c[sect] = p->next;
        else {
            for (; q->next != p; q = q->next)
                ;
            q->next = p->next;
        }
        p->next = D_0607441c;
        D_0607441c = p;
        D_06074420--;
    } else {
        if (n == sect)
            p->s36 = -1;
        else
            p->s36 = n;
        p->c0 = (r + 0x8000) >> 16;
    }
}
