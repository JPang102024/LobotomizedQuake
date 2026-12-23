typedef struct { int a, b, c; } item_t;
extern item_t *D_060647a8[];
extern int D_06074cb4, D_06063d90;
extern char D_06061bf0[8];

/* options: back to the normal settings, also for the buttons */
void func_0602d5bc(void)
{
    int i;

    D_060647a8[3][2].b = 7;
    D_060647a8[3][3].b = 7;
    D_060647a8[3][4].b = ((D_06074cb4 >> 9) ^ 1) & 1;
    D_060647a8[3][5].b = 1;
    D_060647a8[3][6].b = 0;
    D_060647a8[3][7].b = 0;
    D_06063d90 = D_060647a8[3][8].b = 1;
    for (i = 0; i < 8; i++)
        D_06061bf0[i] = D_060647a8[4][i].b;
}
