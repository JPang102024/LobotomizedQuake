typedef struct { int a, b, c; } trip_t;
extern int D_06069ba4;
extern int D_06069b64[15];
extern trip_t D_06069c64[15], D_06069d1c[15];

/* let thing v give light of colour (a, b, c). There can be 15 at once */
void func_06018288(int v, int a, int b, int c)
{
    int i;

    if (D_06069ba4 > 14)
        return;
    for (i = 0; i < D_06069ba4; i++)
        if (D_06069b64[i] == v)
            return;
    D_06069c64[D_06069ba4].a = a;
    D_06069c64[D_06069ba4].b = b;
    D_06069c64[D_06069ba4].c = c;
    D_06069d1c[D_06069ba4].a = a;
    D_06069d1c[D_06069ba4].b = b;
    D_06069d1c[D_06069ba4].c = c;
    D_06069b64[D_06069ba4] = v;
    D_06069ba4++;
}
