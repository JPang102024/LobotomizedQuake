typedef struct { short pad; short first, last; char pad2[12]; } rec18_t;   /* 18 bytes */
typedef struct { char pad[36]; int v; } obj40_t;
extern rec18_t *D_060745b4;
extern short *D_06074588;
extern obj40_t *D_0607459c;

/* all walls of moving part i belong to v now, so it hears about touches and shots */
void func_0602a8c0(int i, int v)
{
    int j;

    for (j = D_060745b4[i].first; j <= D_060745b4[i].last; j++)
        D_0607459c[D_06074588[j]].v = v;
}
