#include "ENT.H"
#include "PAD.H"
#include "MKENT.H"
#include "SPAWN.H"
typedef struct {
    unsigned short v[4];
    short sect, flags, f12, tex, tex2, pad[5], ny, nz, pad2[4];
} wall_t;
typedef struct {
    char c0, c1;
    unsigned char w, h;
    unsigned short first;
    char pad[38];
} tex_t;
extern wall_t *D_0607459c;
extern sector_t *D_060745b8;
extern tex_t *D_0607458c;
extern unsigned char *D_060745a8;

#define ADD(texno) {                                    \
        tex_t *t = &D_0607458c[texno];                  \
        c = (t->h + 1) * (t->w + 1);                    \
        for (i = t->first; i < t->first + c; i++)       \
            sum += D_060745a8[t->first];                \
    }

/* average light on sector n's floor (the result is no longer used) */
int func_060365f8(int n)
{
    int i = 0, sum = 0, j, c;

    for (j = D_060745b8[n].first; j <= D_060745b8[n].last; j++)
        if (D_0607459c[j].ny > 0)
            break;
    if (D_0607459c[j].tex != -1)
        ADD(D_0607459c[j].tex);
    if (D_0607459c[j].tex2 != -1)
        ADD(D_0607459c[j].tex2);
    sum /= i;
    if (sum > 20)
        sum = 20;
    else if (sum > 0)
        sum = 10;
    return 16;
}
