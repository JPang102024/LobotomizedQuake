extern int D_060662b8[2];
extern int D_06066278[2][8];

/* give back block v; only works for the last one taken */
void func_06012f80(int v)
{
    int i;

    for (i = 0; i < 2; i++) {
        int j = (D_060662b8[i] - 1) & 7;
        if (D_06066278[i][j] == v) {
            D_060662b8[i] = j;
            break;
        }
    }
}
