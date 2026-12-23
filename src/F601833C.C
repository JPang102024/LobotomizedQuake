extern int D_06069b64[15];
extern char D_06063d69;
extern char D_06069dd4[];

/* v stops giving light */
void func_0601833c(int v)
{
    int i;

    for (i = 0; i < 15; i++)
        if (D_06069b64[i] == v)
            break;
    if (i != 15) {
        D_06063d69 = 1;
        D_06069dd4[i] = 1;
    }
}
