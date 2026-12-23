typedef struct { short a, b, c, d; } v8_t;
typedef struct { char pad[11]; unsigned char flags; char pad2[4]; } box_t;   /* 16 bytes */
extern int D_060681f0;
extern int D_06063ce0[];
extern short *D_060b0a20, *D_060b0a0c;
extern v8_t *D_060b0a30, *D_060b0a1c;
extern int D_06068174[15], D_060681b4[16], D_060681f4[15];
extern box_t D_060815c0[];

/* number the active groups and tag their boxes with the group number */
void func_060166f8(void)
{
    int i, j, k, s;

    D_060681f0 = 0;
    for (i = 0; D_06063ce0[i]; i++) {
        k = D_06063ce0[i];
        if (D_060b0a20[k] < 0)
            continue;
        s = D_060b0a20[k];
        D_06068174[D_060681f0] = D_060b0a30[D_060b0a0c[s]].a;
        D_060681b4[D_060681f0] = D_060b0a30[D_060b0a0c[s + 1]].a;
        for (j = D_060b0a0c[s]; j < D_060b0a0c[s + 1]; j++)
            D_060815c0[D_060b0a1c[D_060b0a30[j].a].c].flags =
                (D_060815c0[D_060b0a1c[D_060b0a30[j].a].c].flags & 15) | ((D_060681f0 + 1) << 4);
        D_060681f0++;
    }
    for (i = 0; i < 15; i++)
        D_060681f4[i] = D_06068174[i];
}
