#include "ENT.H"
#include "PAD.H"
typedef struct { vec_t a; int b; vec_t c; int d; char e0, e1, e2, e3, e4, e5; } q_t;   /* 40 bytes */
extern int D_06064e48;
extern q_t D_060cd440[16];
extern void func_0603e5f4(vec_t *, int, vec_t *, int, char, char, char, char, char, char);

/* run the queued requests */
void func_0603e188(void)
{
    int i;

    for (i = 0; i < D_06064e48; i++)
        func_0603e5f4(&D_060cd440[i].a, D_060cd440[i].b, &D_060cd440[i].c, D_060cd440[i].d,
                      D_060cd440[i].e0, D_060cd440[i].e1, D_060cd440[i].e2,
                      D_060cd440[i].e3, D_060cd440[i].e4, D_060cd440[i].e5);
    D_06064e48 = 0;
}
