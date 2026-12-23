extern int D_0606815c, D_060681f0;
extern int D_060681f4[], D_060681b4[], D_06068174[];

/* moving textures: the next picture, every other step */
void func_060166a4(void)
{
    int i;

    D_0606815c = !D_0606815c;
    if (D_0606815c != 0)
        return;
    for (i = 0; i < D_060681f0; i++)
        if (++D_060681f4[i] >= D_060681b4[i])
            D_060681f4[i] = D_06068174[i];
}
