typedef struct { int x, y, z; } vec_t;
typedef struct { vec_t a; int b; vec_t c; int d; char e0, e1, e2, e3, e4, e5; } q_t;   /* 40 bytes */
extern int D_06064e48;
extern q_t D_060cd440[16];

/* queue one request (at most 16) */
void func_0603e0b4(vec_t *v1, int b, vec_t *v2, int d, char e0, char e1, char e2, char e3, char e4, char e5)
{
    if (D_06064e48 > 15)
        return;
    D_060cd440[D_06064e48].a = *v1;
    D_060cd440[D_06064e48].b = b;
    D_060cd440[D_06064e48].c = *v2;
    D_060cd440[D_06064e48].d = d;
    D_060cd440[D_06064e48].e0 = e0;
    D_060cd440[D_06064e48].e1 = e1;
    D_060cd440[D_06064e48].e2 = e2;
    D_060cd440[D_06064e48].e3 = e3;
    D_060cd440[D_06064e48].e4 = e4;
    D_060cd440[D_06064e48].e5 = e5;
    D_06064e48++;
}
