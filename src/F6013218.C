typedef struct { char pad[14]; short limit; char pad2[12]; } band_t;   /* 28 bytes */
extern int D_06074578;
extern band_t *D_060745b8;

/* the sector that wall v belongs to */
int func_06013218(int v)
{
    int i;

    for (i = 0; i < D_06074578; i++)
        if (v <= D_060745b8[i].limit)
            break;
    return i;
}
