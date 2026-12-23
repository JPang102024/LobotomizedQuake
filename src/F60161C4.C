typedef struct { int a; char c4, c5, p6[2]; int b; char c12, c13, p14[2]; char c16, p17[3]; } vol_t;

/* play a music track, once or again and again */
void func_060161c4(int track, int loop)
{
    vol_t v;

    v.a = 2;
    v.c4 = track;
    v.c5 = 0;
    v.b = 2;
    v.c12 = track;
    v.c13 = 0;
    v.c16 = loop ? 15 : 0;
    func_0604e4ec(&v);
}
