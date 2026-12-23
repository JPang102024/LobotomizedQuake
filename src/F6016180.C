typedef struct { int a; char c4, c5, p6[2]; int b; char c12, c13, p14[2]; char c16, p17[3]; } vol_t;

/* play music tracks 2 to 12, again and again */
void func_06016180(void)
{
    vol_t v;

    v.a = 2;
    v.c4 = 2;
    v.c5 = 0;
    v.b = 2;
    v.c12 = 12;
    v.c13 = 0;
    v.c16 = 15;
    func_0604e4ec(&v);
}
