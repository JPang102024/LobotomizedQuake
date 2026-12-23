typedef struct { int a; int b; short s; char c; char pad[5]; } rec16_t;   /* 16 bytes */
extern rec16_t D_060815c0[];

/* how picture i is stored (see func_060174d8) */
int func_06016854(int i)
{
    return D_060815c0[i].c;
}

/* the picture data of i */
int func_06016868(int i)
{
    return D_060815c0[i].a;
}
