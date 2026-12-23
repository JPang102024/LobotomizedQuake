#include "READ16.H"
typedef struct { int a, b, c, d, e; char f, g; } hdr_t;

/* read a header record from the stream */
static __inline__ char read8(void)
{
    return D_06074594[D_0606a490++];
}

/* the same, into another kind of record */
hdr_t *func_0602ab24(hdr_t *h)
{
    unsigned short v;

    h->a = read16();
    h->b = read16() << 16;
    h->c = read16() << 16;
    v = read16();
    h->d = v << 16;
    h->e = read16();
    h->f = read8();
    h->g = read8();
    return h;
}
