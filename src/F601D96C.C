typedef struct { char pad[12]; char c; char pad2[3]; } ent16_t;
extern unsigned char D_06063d98;
extern int D_06069f80;
extern ent16_t D_060b0a50[];

/* the clock that tells which sounds were used last */
void func_0601d96c(void)
{
    int i;

    if (++D_06063d98 == 0) {
        D_06063d98 = 1;
        for (i = 0; i < D_06069f80; i++)
            D_060b0a50[i].c = 0;
    }
}
