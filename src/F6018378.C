typedef struct { int x, y, z; } vec_t;
extern int D_06069ba4, D_06069ba0;
extern char D_06063d68, D_06063d69;
extern vec_t D_06069c64[], D_06069d1c[];
extern int D_06069b64[];
extern char D_06069dd4[];

/* restore saved positions, then compact the list dropping marked entries */
void func_06018378(void)
{
    int i, n;

    D_06069ba0 = D_06069ba4;
    if (D_06063d68) {
        D_06063d68 = 0;
        for (n = 0; n < 15; n++)
            {D_06069c64[n].x = D_06069d1c[n].x;
D_06069c64[n].y = D_06069d1c[n].y;
D_06069c64[n].z = D_06069d1c[n].z;
}
    }
    if (D_06063d69) {
        n = 0;
        for (i = 0; i < D_06069ba0; i++) {
            if (D_06069dd4[i] == 0) {
                if (n != i) {
                    D_06069b64[n] = D_06069b64[i];
                    D_06069c64[n].x = D_06069c64[i].x;
D_06069c64[n].y = D_06069c64[i].y;
D_06069c64[n].z = D_06069c64[i].z;
D_06069d1c[n].x = D_06069c64[n].x;
D_06069d1c[n].y = D_06069c64[n].y;
D_06069d1c[n].z = D_06069c64[n].z;

                }
                n++;
            } else
                D_06069dd4[i] = 0;
        }
        D_06069ba0 = n;
        D_06069ba4 = n;
        D_06063d69 = 0;
    }
}
