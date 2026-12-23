typedef struct { char pad[12]; short first, last; char pad2[12]; } band_t;   /* 28 bytes */
typedef struct { char pad[28]; short active; char pad2[6]; int v; } obj40_t;
extern band_t *D_060745b8;
extern obj40_t *D_0607459c;

/* the floors of sector i belong to v now */
void func_06036420(int i, int v)
{
    band_t *b = D_060745b8;
    int j;

    for (j = b[i].first; j <= D_060745b8[i].last; j++)
        if (D_0607459c[j].active > 0)
            D_0607459c[j].v = v;
}
