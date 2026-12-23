typedef struct { char pad[12]; short first, last; char pad2[12]; } band_t;   /* 28 bytes */
typedef struct { char pad[36]; int v; } obj40_t;
extern band_t *D_060745b8;
extern obj40_t *D_0607459c;

/* all walls and floors of sector i belong to v now */
void func_06036474(int i, int v)
{
    int j;

    for (j = D_060745b8[i].first; j <= D_060745b8[i].last; j++)
        D_0607459c[j].v = v;
}
