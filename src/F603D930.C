#include "ENT.H"
#include "FIXED.H"
typedef struct { int first, f4, n, f12, scale; vec_t mid; int pad[5]; } model_t;     /* 52 bytes */
typedef struct { signed char x, y, z; } pt_t;
extern short *D_060b0a0c;
extern v8_t *D_060b0a30, *D_060b0a1c;
extern model_t *D_060b09f8;
extern pt_t *D_060b0a28;
typedef struct { info_t *info; short first, busy; } job_t;
typedef struct { int m[3][4]; } mat_t;
typedef struct { mat_t m; int n, src, dst; } work_t;
typedef struct { short n; int *cur, *base; } stack_t;
extern job_t D_060c7200[];
extern vec_t D_060c7400[], D_06071238[];
extern int D_06071224, D_06071220, D_06064e14, D_06071230, D_06071234;
extern work_t D_060cd400;
extern mat_t *D_0607122c;
extern void func_06043f48(), func_0604c0c0(), func_0604c1f4(), func_0604c11a(), func_0604e6ec();

/* give the second processor the next model to transform */
void func_0603d930(void)
{
    info_t *o = D_060c7200[D_06071224].info;
    model_t *m;
    int i, j, k, n, scale, src, to;
    stack_t st;

    if (D_06064e14)
        return;
    if (D_06071224 == D_06071220)
        return;
    k = D_060b0a1c[D_060b0a30[o->f40 + D_060b0a0c[o->s70]].a].c;
    D_060cd400.n = n = D_060b09f8[k].n;
    m = &D_060b09f8[k];
    if (D_06071230 + n + 22 > 2047) {
        if (D_06071234 <= n + 22)
            return;
        D_06071230 = 0;
    }
    D_060c7200[D_06071224].first = D_06071230;
    D_060c7200[D_06071224].busy = 1;
    D_060cd400.src = (int)&D_060b0a28[m->first] >> 2;
    D_060cd400.dst = (int)&D_060c7400[D_06071230] >> 2;
    D_06071230 += n;
    if (D_060cd400.src <= 0x17fffff) {
        to = (int)D_06071238;
        src = D_060cd400.src << 2;
        func_06043f48(to, src, D_060cd400.n * 3 + 10);
        D_060cd400.src = to >> 2;
    }
    D_060cd400.m = *D_0607122c;
    st.cur = D_060cd400.m.m[0];
    st.base = D_060cd400.m.m[0];
    st.n = 1;
    func_0604c0c0(&st, o->pos.x, o->pos.y - o->radius, o->pos.z);
    func_0604c1f4(&st, o->f76);
    func_0604c11a(&st, o->f80);
    func_0604c0c0(&st, D_060b09f8[k].mid.x, D_060b09f8[k].mid.y, D_060b09f8[k].mid.z);
    for (i = 0, scale = D_060b09f8[k].scale; i < 3; i++)
        for (j = 0; j < 3; j++)
            D_060cd400.m.m[i][j] = FIXED_MUL(D_060cd400.m.m[i][j], scale);
    D_06064e14 = 1;
    func_0604e6ec(0);
}
