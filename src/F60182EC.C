typedef struct { int a, b, c; } trip_t;
extern int D_06069b64[15];
extern trip_t D_06069d1c[15];
extern char D_06063d68;

/* change the light that v gives */
void func_060182ec(int v, int a, int b, int c)
{
    int i;

    for (i = 0; i < 15; i++)
        if (D_06069b64[i] == v)
            break;
    if (i != 15) {
        D_06069d1c[i].a = a;
        D_06069d1c[i].b = b;
        D_06069d1c[i].c = c;
        D_06063d68 = 1;
    }
}
