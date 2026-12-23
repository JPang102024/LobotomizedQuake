typedef struct { int a, b; short s; char c10, flags; int d; } rec16_t;   /* 16 bytes */
typedef struct { char pad[16]; int n; int pad2; rec16_t **list; int pad3[2]; } grp_t;   /* 36 bytes */
extern rec16_t D_060815c0[], D_060847b0[];
extern grp_t D_06063c08[6];

/* forget which pictures are in video memory, except those that always stay there */
void func_06016950(void)
{
    int i, j;

    for (i = 0; i < 800; i++)
        if (!(D_060815c0[i].flags & 1))
            D_060815c0[i].s = -1;
    for (i = 0; i < 6; i++)
        for (j = 0; j < D_06063c08[i].n; j++)
            if (D_06063c08[i].list[j] && !(D_06063c08[i].list[j]->flags & 1))
                D_06063c08[i].list[j] = 0;
}
